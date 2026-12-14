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

    return S_OK;
}

void CAnimation::Update_TransformationMatrices(const vector<shared_ptr<class CBone>>& Bones, f32_t fTimeDelta)
{
    m_fCurrentTrackPosition += m_fTickPerSecond * fTimeDelta;

    if (m_fCurrentTrackPosition >= m_fDuration)
    {

    }

    for (auto& pChannel : m_Channels)
    {
        pChannel->Update_TransformationMatrix(Bones, m_fCurrentTrackPosition);
    }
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
