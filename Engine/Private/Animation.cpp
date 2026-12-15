#include "Animation.h"
#include "Channel.h"

#include "Bone.h"

CAnimation::CAnimation(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CComponent { pDevice, pContext }
{
}

CAnimation::CAnimation(const CAnimation& Prototype)
    : CComponent{ Prototype }
    , m_fDuration{ Prototype.m_fDuration }
    , m_fTickPerSecond{ Prototype.m_fTickPerSecond }
    , m_iNumChannels{ Prototype.m_iNumChannels }
    , m_Channels{ Prototype.m_Channels }                            /* 키프레임은 공유 */
    , m_iLeftKeyFrameIndices{ Prototype.m_iLeftKeyFrameIndices }    /* 재생 위치는 복제본마다 따로 */
    , m_BoneIndices{ Prototype.m_BoneIndices }
{
    strcpy_s(m_szName, Prototype.m_szName);
}

HRESULT CAnimation::Initialize_Prototype(const char_t* pAnimFilePath)
{
    /* 1. 애니메이션 파일 개방 */
    HANDLE  hFile = CreateFileA(pAnimFilePath, GENERIC_READ, NULL, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (INVALID_HANDLE_VALUE == hFile)
    {
        MSG_BOX("File Read Failed : Animation");
        return E_FAIL;
    }

    /* 2. 애니메이션 파일 읽기 */

    /* [헤더] */
    char_t      szMagic[4] = {};
    uint32_t    iVersion = {};

    if (!Read_Bytes(hFile, szMagic, sizeof szMagic) || 0 != memcmp(szMagic, "CANM", 4) ||
        !Read(hFile, iVersion) || 1 != iVersion)
    {
        CloseHandle(hFile);
        return E_FAIL;
    }

    /* [애니메이션] */
    if (!Read_Name(hFile, m_szName) ||
        !Read(hFile, m_fDuration) ||
        !Read(hFile, m_fTickPerSecond) ||
        !Read(hFile, m_iNumChannels))
    {
        CloseHandle(hFile);
        return E_FAIL;
    }

    /* [채널] */
    m_Channels.reserve(m_iNumChannels);

    for (uint32_t i = 0; i < m_iNumChannels; i++)
    {
        auto    pChannel = CChannel::Create(hFile);
        if (nullptr == pChannel)
        {
            CloseHandle(hFile);
            return E_FAIL;
        }

        m_Channels.push_back(pChannel);
    }

    /* 3. 애니메이션 파일 소멸 */
    CloseHandle(hFile);

    m_iLeftKeyFrameIndices.resize(m_iNumChannels);

    return S_OK;
}

HRESULT CAnimation::Initialize(void* pArg)
{
    return S_OK;
}

bool_t CAnimation::Update_TransformationMatrices(const vector<shared_ptr<class CBone>>& Bones, bool_t isLoop, f32_t fTimeDelta)
{
    m_fCurrentTrackPosition += m_fTickPerSecond * fTimeDelta;

    if (m_fCurrentTrackPosition >= m_fDuration)
    {
        if (false == isLoop)
            return false;

        Reset();
    }

    for (uint32_t i = 0; i < m_iNumChannels; ++i)
    {
        /* 이 모델에 없는 뼈의 채널은 건너뛴다. */
        if (-1 == m_BoneIndices[i])
            continue;

        m_Channels[i]->Update_TransformationMatrix(Bones, m_BoneIndices[i], &m_iLeftKeyFrameIndices[i], m_fCurrentTrackPosition);
    }

    return true;
}

HRESULT CAnimation::Bind_Bones(const vector<shared_ptr<class CBone>>& Bones)
{
    if (m_Channels.size() != m_iNumChannels)
        return E_FAIL;

    m_BoneIndices.clear();
    m_BoneIndices.reserve(m_iNumChannels);

    for (auto& pChannel : m_Channels)
    {
        int32_t     iBoneIndex = { -1 };

        for (size_t j = 0; j < Bones.size(); ++j)
        {
            if (Bones[j]->Compare_Name(pChannel->Get_Name()))
            {
                iBoneIndex = static_cast<int32_t>(j);
                break;
            }
        }

        m_BoneIndices.push_back(iBoneIndex);
    }

    Reset();

    return S_OK;
}

void CAnimation::Reset()
{
    m_fCurrentTrackPosition = 0.f;

    for (auto& iKeyFrameIndex : m_iLeftKeyFrameIndices)
        iKeyFrameIndex = 0;
}

shared_ptr<CAnimation> CAnimation::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pAnimFilePath)
{
    auto    pInstance = shared_ptr<CAnimation>(new CAnimation(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype(pAnimFilePath)))
    {
        MSG_BOX("Failed to Created : CAnimation");
        pInstance.reset();
    }

    return pInstance;
}

shared_ptr<CPrototype> CAnimation::Clone(void* pArg)
{
    auto    pInstance = shared_ptr<CAnimation>(new CAnimation(*this));

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX("Failed to Cloned : CAnimation");
        pInstance.reset();
    }

    return pInstance;
}