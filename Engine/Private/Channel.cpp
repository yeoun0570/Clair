#include "Channel.h"

#include "Bone.h"

CChannel::CChannel()
{
}

HRESULT CChannel::Initialize(HANDLE hFile)
{
    /* Converter 의 Write_Channel 순서 : 뼈 이름 → 키프레임 개수 → KEYFRAME 배열 */
    if (!Read_Name(hFile, m_szName))
        return E_FAIL;

    if (!Read(hFile, m_iNumKeyFrames) || 0 == m_iNumKeyFrames)
        return E_FAIL;

    m_KeyFrames.resize(m_iNumKeyFrames);

    if (!Read_Bytes(hFile, m_KeyFrames.data(), sizeof(KEYFRAME) * m_iNumKeyFrames))
        return E_FAIL;

    return S_OK;
}

void CChannel::Update_TransformationMatrix(const vector<shared_ptr<class CBone>>& Bones, int32_t iBoneIndex, uint32_t* pLeftKeyFrameIndex, f32_t fCurrentTrackPosition)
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

    Bones[iBoneIndex]->Set_TransformationMatrix(TransformationMatrix);
}

shared_ptr<CChannel> CChannel::Create(HANDLE hFile)
{
    auto    pInstance = unique_ptr<CChannel>(new CChannel());

    if (FAILED(pInstance->Initialize(hFile)))
    {
        MSG_BOX("Failed to Created : CChannel");
        pInstance.reset();
    }

    return pInstance;
}
