#include "Channel.h"

#include "Model.h"
#include "Bone.h"

CChannel::CChannel()
{
}

HRESULT CChannel::Initialize(shared_ptr<class CModel> pModel, const aiNodeAnim* pAIChannel)
{
    strcpy_s(m_szName, pAIChannel->mNodeName.C_Str());

    
    m_iNumKeyFrames = max(pAIChannel->mNumScalingKeys, pAIChannel->mNumRotationKeys);
    m_iNumKeyFrames = max(m_iNumKeyFrames, pAIChannel->mNumPositionKeys);

    float3_t        vScale{};
    float4_t        vRotation{};
    float3_t        vPosition{};

    for (uint32_t i = 0; i < m_iNumKeyFrames; i++)
    {
        KEYFRAME        KeyFrame{};

        if (i < pAIChannel->mNumScalingKeys)
        {
            memcpy(&vScale, &pAIChannel->mScalingKeys[i].mValue, sizeof float3_t);
            KeyFrame.fTrackPosition = pAIChannel->mScalingKeys[i].mTime;
        }

        if (i < pAIChannel->mNumRotationKeys)
        {
            // memcpy(&vRotation, &pAIChannel->mRotationKeys[i], sizeof float4_t);
            vRotation.x = pAIChannel->mRotationKeys[i].mValue.x;
            vRotation.y = pAIChannel->mRotationKeys[i].mValue.y;
            vRotation.z = pAIChannel->mRotationKeys[i].mValue.z;
            vRotation.w = pAIChannel->mRotationKeys[i].mValue.w;

            KeyFrame.fTrackPosition = pAIChannel->mRotationKeys[i].mTime;
        }

        if (i < pAIChannel->mNumPositionKeys)
        {
            memcpy(&vPosition, &pAIChannel->mPositionKeys[i].mValue, sizeof float3_t);
            KeyFrame.fTrackPosition = pAIChannel->mPositionKeys[i].mTime;
        }

        KeyFrame.vScale = vScale;
        KeyFrame.vRotation = vRotation;
        KeyFrame.vPosition = vPosition;

        m_KeyFrames.push_back(KeyFrame);
    }

    m_iBoneIndex = pModel->Get_BoneIndex(m_szName);


    return S_OK;
}

void CChannel::Update_TransformationMatrix(const vector<shared_ptr<class CBone>>& Bones, uint32_t* pLeftKeyFrameIndex, f32_t fCurrentTrackPosition)
{
    matrix_t        TransformationMatrix{};
    vector_t        vScale{}, vRotation{}, vTranslation{};

    /* 보간이 필요없다. */
    auto        LastKeyFrame = m_KeyFrames.back();


    if (fCurrentTrackPosition >= LastKeyFrame.fTrackPosition)
    {
        vScale = XMLoadFloat3(&LastKeyFrame.vScale);
        vRotation = XMLoadFloat4(&LastKeyFrame.vRotation);
        vTranslation = XMVectorSetW(XMLoadFloat3(&LastKeyFrame.vPosition), 1.f);
    }

    else
    {
        while(fCurrentTrackPosition >= m_KeyFrames[*pLeftKeyFrameIndex + 1].fTrackPosition)
            ++*pLeftKeyFrameIndex;

        f32_t       fRatio = (fCurrentTrackPosition - m_KeyFrames[*pLeftKeyFrameIndex].fTrackPosition) /
            (m_KeyFrames[*pLeftKeyFrameIndex + 1].fTrackPosition - m_KeyFrames[*pLeftKeyFrameIndex].fTrackPosition);

        vector_t    vLeftScale = XMLoadFloat3(&m_KeyFrames[*pLeftKeyFrameIndex].vScale);
        vector_t    vRightScale = XMLoadFloat3(&m_KeyFrames[*pLeftKeyFrameIndex + 1].vScale);
        vScale = XMVectorLerp(vLeftScale, vRightScale, fRatio);

        vector_t    vLeftRotation = XMLoadFloat4(&m_KeyFrames[*pLeftKeyFrameIndex].vRotation);
        vector_t    vRightRotation = XMLoadFloat4(&m_KeyFrames[*pLeftKeyFrameIndex + 1].vRotation);
        vRotation = XMQuaternionSlerp(vLeftRotation, vRightRotation, fRatio);

        vector_t    vLeftPosition = XMLoadFloat3(&m_KeyFrames[*pLeftKeyFrameIndex].vPosition);
        vector_t    vRightPosition = XMLoadFloat3(&m_KeyFrames[*pLeftKeyFrameIndex + 1].vPosition);
        vTranslation = XMVectorSetW(XMVectorLerp(vLeftPosition, vRightPosition, fRatio), 1.f);
    }

    TransformationMatrix = XMMatrixAffineTransformation(vScale, XMVectorSet(0.f, 0.f, 0.f, 1.f), vRotation, vTranslation);

    Bones[m_iBoneIndex]->Set_TransformationMatrix(TransformationMatrix);
}

shared_ptr<CChannel> CChannel::Create(shared_ptr<class CModel> pModel, const aiNodeAnim* pAIChannel)
{
    auto    pInstance = unique_ptr<CChannel>(new CChannel());

    if (FAILED(pInstance->Initialize(pModel, pAIChannel)))
    {
        MSG_BOX("Failed to Created : CChannel");
        pInstance.reset();
    }

    return pInstance;
}
