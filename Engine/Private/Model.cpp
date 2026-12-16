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
    // , m_Bones{ Prototype.m_Bones }
    // , m_Animations { Prototype.m_Animations }
{
    for (auto& pPrototypeBone : Prototype.m_Bones)
        m_Bones.push_back(pPrototypeBone->Clone());

    for (auto& Pair : Prototype.m_Animations)
        m_Animations.emplace(Pair.first, static_pointer_cast<CAnimation>(Pair.second->Clone(nullptr)));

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

const float4x4_t* CModel::Get_CombinedTransformationMatrix(const char_t* pBoneName) const
{
    auto    iter = find_if(m_Bones.begin(), m_Bones.end(), [&](shared_ptr<CBone> pBone)->bool_t {
        return pBone->Compare_Name(pBoneName);
        });

    if (iter == m_Bones.end())
        return nullptr;

    return (*iter)->Get_CombinedTransformationMatrixPtr();
}


void CModel::Set_Animation(const wstring_t& strAnimTag, bool_t iLoop)
{
    auto    pAnimation = Find_Animation(strAnimTag);

    if (nullptr == pAnimation || m_pCurrentAnimation == pAnimation)
        return;

    m_isAnimLoop = iLoop;
    m_pCurrentAnimation = pAnimation;
    m_pCurrentAnimation->Reset();
}

HRESULT CModel::Initialize_Prototype(const char_t* pModelFilePath)
{
    /* 1. 모델 파일 개방 */
    HANDLE  hFile = CreateFileA(pModelFilePath,
        GENERIC_READ,
        NULL,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL);

    if (hFile == INVALID_HANDLE_VALUE)
    {
        MSG_BOX("File Read Failed : Model");
        return E_FAIL;
    }

    /* 2-1. 모델 읽기 순서 : Coverter와 똑같이(크기로 읽으니까 순서 같아야 됨) 헤더 → 뼈 → 메시 → 재질 순서대로 */

     /* [헤더] */
    char_t      szMagic[4] = {};
    uint32_t    iVersion = {};
    uint32_t    iType = {};

    if (!Read_Bytes(hFile, szMagic, sizeof szMagic) ||
        !Read(hFile, iVersion) ||
        !Read(hFile, iType))
    {
        CloseHandle(hFile);
        return E_FAIL;
    }

    m_eType = static_cast<MODEL>(iType);

    /* [뼈] */
    if (FAILED(Ready_Bones(hFile)))
    {
        CloseHandle(hFile);
        return E_FAIL;
    }

    /* [메시] */
    if (FAILED(Ready_Meshes(m_eType, hFile)))
    {
        CloseHandle(hFile);
        return E_FAIL;
    }
    
    /* [재질] */
    if (FAILED(Ready_Materials(hFile)))
    {
        CloseHandle(hFile);
        return E_FAIL;
    }

    /* 3. 모델 파일 소멸 */
    CloseHandle(hFile);

    return S_OK;
}

HRESULT CModel::Initialize(void* pArg)
{
    return S_OK;
}

bool_t CModel::Play_Animation(f32_t fTimeDelta)
{
    /* 리더가 있으면 : 내 애니메이션 대신 리더의 로컬 행렬을 복사하고, Combined 는 내 계층으로 직접 계산한다.
       (루트는 복사하지 않음 → 파츠마다 다른 RootNode 축 변환이 그대로 유지된다) */
    if (nullptr != m_pLeaderModel)
    {
        for (size_t i = 0; i < m_Bones.size(); ++i)
        {
            if (-1 != m_LeaderBoneIndices[i])
                m_Bones[i]->Set_TransformationMatrix(m_pLeaderModel->m_Bones[m_LeaderBoneIndices[i]]->Get_TransformationMatrix());

            m_Bones[i]->Update_CombinedTransformationMatrix(m_Bones);
        }

        return true;
    }

    /* 애니메이션이 없거나 아직 선택되지 않았으면 뼈 행렬만 갱신한다. */
    if (nullptr == m_pCurrentAnimation)
    {
        for (auto& pBone : m_Bones)
            pBone->Update_CombinedTransformationMatrix(m_Bones);
        return false;
    }

    /* 1. 현재 재생하고자하는 애니메이션에 맞게끔 뼈들의 상태(m_TransformationMatrix)를 셋팅한다.  */
    m_isAnimFinished = !m_pCurrentAnimation->Update_TransformationMatrices(m_Bones, m_isAnimLoop, fTimeDelta);

    /* 2. 모든 뼈들을 순회하면서 갱신된 m_TransformationMatrix행렬을 바탕으로하여 
    m_CombinedTransformationMatrix를 셋팅한다.*/
    for (auto& pBone : m_Bones)
    {
        if (nullptr != pBone)
            pBone->Update_CombinedTransformationMatrix(m_Bones);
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

HRESULT CModel::Bind_JsonTexture_PixelShader(uint32_t iMeshIndex, uint32_t iJsonIndex, uint32_t iSlot)
{
    auto    iMaterialIndex = m_Meshes[iMeshIndex]->Get_MaterialIndex();

    if (iMaterialIndex >= m_iNumMaterials)
        return E_FAIL;

    return m_Materials[iMaterialIndex]->Bind_JsonTexture_PixelShader(iJsonIndex, iSlot);
}

HRESULT CModel::Bind_BoneMatrix_VertexShader(uint32_t iMeshIndex, uint32_t iSlot)
{
    return m_Meshes[iMeshIndex]->Bind_BoneMatrix_VertexShader(m_Bones, iSlot);    
}

HRESULT CModel::Bind_Leader(shared_ptr<CModel> pLeaderModel)
{
    /* 이 모델의 뼈가 pLeaderModel 의 같은 이름 뼈를 따라 움직이도록 연결한다 (Leader Pose) */
    if (nullptr == pLeaderModel)
        return E_FAIL;

    m_LeaderBoneIndices.clear();
    m_LeaderBoneIndices.reserve(m_Bones.size());

    for (auto& pBone : m_Bones)
    {
        /* 루트는 따라가지 않는다 (파일마다 축 변환이 다를 수 있음). 나머지는 이름으로 찾고, 없으면 -1 */
        if (pBone->Is_Root())
            m_LeaderBoneIndices.push_back(-1);
        else
            m_LeaderBoneIndices.push_back(pLeaderModel->Get_BoneIndex(pBone->Get_Name()));
    }

    m_pLeaderModel = pLeaderModel;

    return S_OK;
}

HRESULT CModel::Ready_Bones(HANDLE hFile)
{
    uint32_t    iNumBones = {};
    if (!Read(hFile, iNumBones))     // Write_Bones의 첫 줄: 뼈 개수
        return E_FAIL;

    m_Bones.reserve(iNumBones);

    for (uint32_t i = 0; i < iNumBones; ++i)
    {
        auto    pBone = CBone::Create(hFile);   // 이름, 부모 인덱스, 행렬을 하나씩 이어서 읽음
        if (nullptr == pBone)
            return E_FAIL;

        m_Bones.push_back(pBone);
    }

    return S_OK;
}

HRESULT CModel::Ready_Meshes(MODEL eType, HANDLE hFile)
{
    if (!Read(hFile, m_iNumMeshes))
        return E_FAIL;

    m_Meshes.reserve(m_iNumMeshes);

    for (uint32_t i = 0; i < m_iNumMeshes; i++)
    {
        auto        pMesh = CMesh::Create(m_pDevice, m_pContext, eType, hFile);
        if (nullptr == pMesh)
            return E_FAIL;
        
        m_Meshes.push_back(pMesh);
        
    }

    
    return S_OK;
}

HRESULT CModel::Ready_Materials(HANDLE hFile)
{
    if (!Read(hFile, m_iNumMaterials))
        return E_FAIL;

    for (uint32_t i = 0; i < m_iNumMaterials; i++)
    {
        auto    pMaterial = CMaterial::Create(m_pDevice, m_pContext, hFile);
        if (nullptr == pMaterial)
            return E_FAIL;

        m_Materials.push_back(pMaterial);
    }

    return S_OK;
}

HRESULT CModel::Add_Animation(const wstring_t& strAnimTag, shared_ptr<class CAnimation> pAnimation)
{
    if (nullptr == pAnimation || nullptr != Find_Animation(strAnimTag))
        return E_FAIL;

    /* 이 모델의 뼈 이름으로 번호표를 만든다. 반드시 원형이 아니라 Clone 한 애니메이션을 넘길 것 */
    if (FAILED(pAnimation->Bind_Bones(m_Bones)))
        return E_FAIL;

    m_Animations.emplace(strAnimTag, pAnimation);

    return S_OK;
}

shared_ptr<class CAnimation> CModel::Find_Animation(const wstring_t& strAnimTag)
{
    auto    iter = m_Animations.find(strAnimTag);
    if (iter == m_Animations.end())
        return nullptr;

    return iter->second;
}


shared_ptr<CModel> CModel::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pModelFilePath)
{
    auto    pInstance = shared_ptr<CModel>(new CModel(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype(pModelFilePath)))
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


