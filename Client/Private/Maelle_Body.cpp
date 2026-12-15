#include "Maelle_Body.h"

#include "GameInstance.h"
#include "Maelle.h"

CMaelle_Body::CMaelle_Body(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CPartObject{ pDevice, pContext }
{
}

HRESULT CMaelle_Body::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CMaelle_Body::Initialize(void* pArg)
{
	auto		pDesc = static_cast<CMaelle_Body::MAELLE_BODY_DESC*>(pArg);

	m_pParentState = pDesc->pParentState;
	m_pLeaderModel = pDesc->pLeaderModel;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (FAILED(m_pModelCom->Bind_Leader(pDesc->pLeaderModel)))
		return E_FAIL;

	return S_OK;
}

void CMaelle_Body::Priority_Update(f32_t fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CMaelle_Body::Update(f32_t fTimeDelta)
{
	__super::Update(fTimeDelta);

	if (false == m_pModelCom->Play_Animation(fTimeDelta))
		int a = 10;

	__super::Compute_CombinedWorldMatrix(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));


}

void CMaelle_Body::Late_Update(f32_t fTimeDelta)
{
	__super::Late_Update(fTimeDelta);


	CGameInstance::Get().Add_RenderGroup(RENDERGROUP::NONBLEND, dynamic_pointer_cast<CGameObject>(shared_from_this()));

}

HRESULT CMaelle_Body::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

	if (FAILED(Bind_Shader_Resources()))
		return E_FAIL;


	uint32_t iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material_PixelShader(i, aiTextureType_DIFFUSE, 0, 0)))
			return E_FAIL;
		if (FAILED(m_pModelCom->Bind_BoneMatrix_VertexShader(i, 2)))
			return E_FAIL;

		m_pModelCom->Render(i);
	}


	if (FAILED(Release_Shader_Resources()))
		return E_FAIL;


	return S_OK;
}

HRESULT CMaelle_Body::Change_Model(const wstring_t& strModelPrototypeTag)
{
	if (m_strModelTag == strModelPrototypeTag)
		return S_OK;

	/* 1. 새 모델 복제 */
	auto	pModel = dynamic_pointer_cast<CModel>(CGameInstance::Get().Clone_Prototype(ETOUI(LEVEL::GAMEPLAY), strModelPrototypeTag));
	if (nullptr == pModel)
		return E_FAIL;

	/* 2. Skeleton 에 연결 (새 모델의 뼈 이름으로 번호표를 다시 만든다) */
	if (FAILED(pModel->Bind_Leader(m_pLeaderModel)))
		return E_FAIL;

	/* 3. 컴포넌트 교체 : map 의 Com_Model 과 멤버 포인터를 둘 다 바꾼다. (예전 모델은 아무도 안 가리키게 되어 자동 해제) */
	m_Components[TEXT("Com_Model")] = pModel;
	m_pModelCom = pModel;
	m_strModelTag = strModelPrototypeTag;

	return S_OK;
}

HRESULT CMaelle_Body::Ready_Components()
{
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Maelle_Body_Default"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;
	
	m_strModelTag = TEXT("Prototype_Component_Model_Maelle_Body_Default");

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VertexShader_AnimMesh"),
		TEXT("Com_VS"), m_pShaderCom[ETOUI(SHADER::VERTEX)])))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_PixelShader_Mesh"),
		TEXT("Com_PS"), m_pShaderCom[ETOUI(SHADER::PIXEL)])))
		return E_FAIL;

	return S_OK;
}

HRESULT CMaelle_Body::Bind_Shader_Resources()
{
	for (auto& pShaderCom : m_pShaderCom)
		pShaderCom->Begin();

	if (FAILED(__super::Bind_VertexShader(0)))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Light_PixelShader(0, ETOUI(P_CB_SLOT::LIGHT))))
		return E_FAIL;

	return S_OK;
}

HRESULT CMaelle_Body::Release_Shader_Resources()
{
	for (auto& pShaderCom : m_pShaderCom)
		pShaderCom->End();

	return S_OK;
}

shared_ptr<CMaelle_Body> CMaelle_Body::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto    pInstance = shared_ptr<CMaelle_Body>(new CMaelle_Body(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CMaelle_Body");
		pInstance.reset();
	}

	return pInstance;
}


shared_ptr<CPrototype> CMaelle_Body::Clone(void* pArg)
{
	auto    pInstance = shared_ptr<CMaelle_Body>(new CMaelle_Body(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CMaelle_Body");
		pInstance.reset();
	}

	return pInstance;
}