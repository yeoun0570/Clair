#include "Bone.h"

CBone::CBone()
{
}

void CBone::Set_TransformationMatrix(fmatrix_t TransformationMatrix)
{
    XMStoreFloat4x4(&m_TransformationMatrix,
        TransformationMatrix);
}

HRESULT CBone::Initialize(HANDLE hFile)
{
    /* Converter의 Write_Bones 순서: 이름 → 부모 인덱스 → 행렬 */
    if (!Read_Name(hFile, m_szName))
        return E_FAIL;

    if (!Read(hFile, m_iParentBoneIndex))
        return E_FAIL;

    if (!Read(hFile, m_TransformationMatrix))
        return E_FAIL;

    XMStoreFloat4x4(&m_CombinedTransformationMatrix, XMMatrixIdentity());

    return S_OK;
}

void CBone::Update_CombinedTransformationMatrix(const vector<shared_ptr<class CBone>>& Bones)
{
    if (-1 == m_iParentBoneIndex)
    {
        XMStoreFloat4x4(&m_CombinedTransformationMatrix,
            XMLoadFloat4x4(&m_TransformationMatrix));
        return;
    }
        
    XMStoreFloat4x4(&m_CombinedTransformationMatrix,
        XMLoadFloat4x4(&m_TransformationMatrix) *
        XMLoadFloat4x4(&Bones[m_iParentBoneIndex]->m_CombinedTransformationMatrix));
}

shared_ptr<CBone> CBone::Create(HANDLE hFile)
{
    auto    pInstance = shared_ptr<CBone>(new CBone());

    if (FAILED(pInstance->Initialize(hFile)))
    {
        MSG_BOX("Failed to Created : CBone");
        pInstance.reset();
    }

    return pInstance;
}

shared_ptr<CBone> CBone::Clone()
{
    return shared_ptr<CBone>(new CBone(*this));
}
