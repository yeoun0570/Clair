#include "Animation.h"
#include "Channel.h"

CAnimation::CAnimation()
{
}

HRESULT CAnimation::Initialize(shared_ptr<class CModel> pModel, const aiAnimation* pAIAnimation)
{
    strcpy_s(m_szName, pAIAnimation->mName.C_Str());

    m_fDuration = pAIAnimation->mDuration;
    m_fTickPerSecond = pAIAnimation->mTicksPerSecond;

    m_iNumChannels = pAIAnimation->mNumChannels;

    for (uint32_t i = 0; i < m_iNumChannels; i++)
    {
        auto    pChannel = CChannel::Create(pModel, pAIAnimation->mChannels[i]);
        if (nullptr == pChannel)
            return E_FAIL;

        m_Channels.push_back(pChannel);
    }

    m_iLeftKeyFrameIndices.resize(m_iNumChannels);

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

    uint32_t        iChannelIndex = {};

    for (auto& pChannel : m_Channels)
    {
        pChannel->Update_TransformationMatrix(Bones, &m_iLeftKeyFrameIndices[iChannelIndex++], m_fCurrentTrackPosition);
    }

    return true;
}

void CAnimation::Reset()
{
    m_fCurrentTrackPosition = 0.f;

    for (auto& iKeyFrameIndex : m_iLeftKeyFrameIndices)
        iKeyFrameIndex = 0;
}

shared_ptr<CAnimation> CAnimation::Create(shared_ptr<class CModel> pModel, const aiAnimation* pAIAnimation)
{
    auto    pInstance = unique_ptr<CAnimation>(new CAnimation());

    if (FAILED(pInstance->Initialize(pModel, pAIAnimation)))
    {
        MSG_BOX("Failed to Created : CAnimation");
        pInstance.reset();
    }

    return pInstance;
}

shared_ptr<CAnimation> CAnimation::Clone()
{
    return shared_ptr<CAnimation>(new CAnimation(*this));
}
