#include "Model.h"
#include "Mesh.h"
#include "Bone.h"

#include "Material.h"
#include "Animation.h"

CModel::CModel(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CComponent { pDevice, pContext }
{
}

CModel::CModel(const CModel& Prototype)
    : CComponent { Prototype }
    , m_eType { Prototype.m_eType }
    , m_iNumMeshes { Prototype.m_iNumMeshes }
    , m_Meshes { Prototype.m_Meshes }
    , m_iNumMaterials{ Prototype.m_iNumMaterials }
    , m_Materials{ Prototype.m_Materials }
    , m_PreTransformMatrix { Prototype.m_PreTransformMatrix }
   // , m_Bones{ Prototype.m_Bones }
    , m_iNumAnimations { Prototype.m_iNumAnimations } 
    // , m_Animations { Prototype.m_Animations }
{
    for (auto& pPrototypeBone : Prototype.m_Bones)
        m_Bones.push_back(pPrototypeBone->Clone());

    for (auto& pPrototypeAnim : Prototype.m_Animations)
        m_Animations.push_back(pPrototypeAnim->Clone());

}

int32_t CModel::Get_BoneIndex(const char_t* pBoneName)
{
    int32_t     iBoneIndex = { -1 };

    auto    iter = find_if(m_Bones.begin(), m_Bones.end(), [&](shared_ptr<CBone> pBone)->bool_t {
        ++iBoneIndex;
        return pBone->Compare_Name(pBoneName);
    });

    if (iter == m_Bones.end())
        return -1;

    return iBoneIndex;
}

void CModel::Set_Animation(uint32_t iAnimIdx, bool_t iLoop)
{
    if (iAnimIdx >= m_iNumAnimations || 
        m_iCurrentAnimIndex == iAnimIdx)
        return;

    m_isAnimLoop = iLoop;
    m_iCurrentAnimIndex = iAnimIdx;

    m_Animations[m_iCurrentAnimIndex]->Reset();
}

HRESULT CModel::Initialize_Prototype(MODEL eType, const char_t* pModelFilePath, fmatrix_t PreTransformMatrix)
{
    m_eType = eType;

    uint32_t        iFlag = aiProcess_ConvertToLeftHanded | aiProcessPreset_TargetRealtime_Fast;

    if (MODEL::NONANIM == m_eType)
        iFlag |= aiProcess_PreTransformVertices;

    m_pAIScene = m_Importer.ReadFile(pModelFilePath, iFlag);
    if (nullptr == m_pAIScene)
        return E_FAIL;

    XMStoreFloat4x4(&m_PreTransformMatrix, PreTransformMatrix);

    if (FAILED(Ready_Bones(m_pAIScene->mRootNode)))
        return E_FAIL;

    if (FAILED(Ready_Meshes(PreTransformMatrix)))
        return E_FAIL;

    if (FAILED(Ready_Materials(pModelFilePath)))
        return E_FAIL;

    if (FAILED(Ready_Animations()))
        return E_FAIL;

    return S_OK;
}

HRESULT CModel::Initialize(void* pArg)
{
    return S_OK;
}

bool_t CModel::Play_Animation(f32_t fTimeDelta)
{
    /* 애니메이션이 없거나 아직 선택되지 않았으면 뼈 행렬만 갱신한다. */
    if (m_Animations.empty() || m_iCurrentAnimIndex < 0)
    {
        for (auto& pBone : m_Bones)
            pBone->Update_CombinedTransformationMatrix(m_Bones, XMLoadFloat4x4(&m_PreTransformMatrix));
        return false;
    }

    /* 1. 현재 재생하고자하는 애니메이션에 맞게끔 뼈들의 상태(m_TransformationMatrix)를 셋팅한다.  */
    m_isAnimFinished = !m_Animations[m_iCurrentAnimIndex]->Update_TransformationMatrices(m_Bones, m_isAnimLoop, fTimeDelta);

    /* 2. 모든 뼈들을 순회하면서 갱신된 m_TransformationMatrix행렬을 바탕으로하여 
    m_CombinedTransformationMatrix를 셋팅한다.*/
    for (auto& pBone : m_Bones)
    {
        if (nullptr != pBone)
            pBone->Update_CombinedTransformationMatrix(m_Bones, XMLoadFloat4x4(&m_PreTransformMatrix));
    }

    return !m_isAnimFinished;
}

HRESULT CModel::Render(uint32_t iMeshIndex)
{       
    if (FAILED(m_Meshes[iMeshIndex]->Begin()))
        return E_FAIL;
    if (FAILED(m_Meshes[iMeshIndex]->Render()))
        return E_FAIL;
    if (FAILED(m_Meshes[iMeshIndex]->End()))
        return E_FAIL;       

    return S_OK;
}

HRESULT CModel::Bind_Material_PixelShader(uint32_t iMeshIndex, aiTextureType eMaterialType, uint32_t iSlot, uint32_t iTextureIndex)
{
    auto    iMaterialIndex = m_Meshes[iMeshIndex]->Get_MaterialIndex();

    if (iMaterialIndex >= m_iNumMaterials)
        return E_FAIL;
    
    return m_Materials[iMaterialIndex]->Bind_PixelShader(eMaterialType, iTextureIndex, iSlot);

    
}

HRESULT CModel::Bind_BoneMatrix_VertexShader(uint32_t iMeshIndex, uint32_t iSlot)
{
    return m_Meshes[iMeshIndex]->Bind_BoneMatrix_VertexShader(m_Bones, iSlot);    
}

HRESULT CModel::Ready_Meshes(fmatrix_t PreTransformMatrix)
{
    m_iNumMeshes = m_pAIScene->mNumMeshes;

    m_Meshes.reserve(m_iNumMeshes);

    for (uint32_t i = 0; i < m_iNumMeshes; i++)
    {
        auto        pMesh = CMesh::Create(m_pDevice, m_pContext, m_eType, dynamic_pointer_cast<CModel>(shared_from_this()), m_pAIScene->mMeshes[i], PreTransformMatrix);
        if (nullptr == pMesh)
            return E_FAIL;

        
        m_Meshes.push_back(pMesh);
        
    }

    
    return S_OK;
}

HRESULT CModel::Ready_Materials(const char_t* pModelFilePath)
{
    m_iNumMaterials = m_pAIScene->mNumMaterials;

    for (uint32_t i = 0; i < m_iNumMaterials; i++)
    {
        auto    pMaterial = CMaterial::Create(m_pDevice, m_pContext, m_pAIScene->mMaterials[i], pModelFilePath);
        if (nullptr == pMaterial)
            return E_FAIL;

        m_Materials.push_back(pMaterial);
    }

    return S_OK;
}

HRESULT CModel::Ready_Bones(const aiNode* pAINode, int32_t iParentIndex)
{
    auto        pBone = CBone::Create(pAINode, iParentIndex);
    if (nullptr == pBone)
        return E_FAIL;

    m_Bones.push_back(pBone);

    int32_t iBoneIndex = m_Bones.size() - 1;

    for (uint32_t i = 0; i < pAINode->mNumChildren; ++i)
        Ready_Bones(pAINode->mChildren[i], iBoneIndex);

    return S_OK;
}

HRESULT CModel::Ready_Animations()
{
    m_iNumAnimations = m_pAIScene->mNumAnimations;

    for (uint32_t i = 0; i < m_iNumAnimations; i++)
    {
        auto        pAnim = CAnimation::Create(dynamic_pointer_cast<CModel>(shared_from_this()), m_pAIScene->mAnimations[i]);
        if (nullptr == pAnim)
            return E_FAIL;

        m_Animations.push_back(pAnim);
    }   

    return S_OK;
}

shared_ptr<CModel> CModel::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, MODEL eType, const char_t* pModelFilePath, fmatrix_t PreTransformMatrix)
{
    auto    pInstance = shared_ptr<CModel>(new CModel(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype(eType, pModelFilePath, PreTransformMatrix)))
    {
        MSG_BOX("Failed to Created : CModel");
        pInstance.reset();
    }

    return pInstance;
}


shared_ptr<CPrototype> CModel::Clone(void* pArg)
{
    auto    pInstance = shared_ptr<CModel>(new CModel(*this));

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX("Failed to Cloned : CModel");
        pInstance.reset();
    }

    return pInstance;
}


