#include "Verso_Body.h"

#include "GameInstance.h"
#include "Verso.h"

CVerso_Body::CVerso_Body(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CPartObject{ pDevice, pContext }
{
}

HRESULT CVerso_Body::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CVerso_Body::Initialize(void* pArg)
{
	auto		pDesc = static_cast<CVerso_Body::BODY_DESC*>(pArg);

	m_pParentState = pDesc->pParentState;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_pModelCom->Set_Animation(3, true);

	return S_OK;
}

void CVerso_Body::Priority_Update(f32_t fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CVerso_Body::Update(f32_t fTimeDelta)
{
	__super::Update(fTimeDelta);


	if (*m_pParentState & CVerso::STATE::IDLE)
		m_pModelCom->Set_Animation(3, true);

	if (*m_pParentState & CVerso::STATE::WALK)
		m_pModelCom->Set_Animation(4, true);

	if (false == m_pModelCom->Play_Animation(fTimeDelta))
		int a = 10;

	__super::Compute_CombinedWorldMatrix(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));


}

void CVerso_Body::Late_Update(f32_t fTimeDelta)
{
	__super::Late_Update(fTimeDelta);


	CGameInstance::Get().Add_RenderGroup(RENDERGROUP::NONBLEND, dynamic_pointer_cast<CGameObject>(shared_from_this()));

}

HRESULT CVerso_Body::Render()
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

HRESULT CVerso_Body::Ready_Components()
{
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Verso_Body"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VertexShader_AnimMesh"),
		TEXT("Com_VS"), m_pShaderCom[ETOUI(SHADER::VERTEX)])))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_PixelShader_Mesh"),
		TEXT("Com_PS"), m_pShaderCom[ETOUI(SHADER::PIXEL)])))
		return E_FAIL;

	return S_OK;
}

HRESULT CVerso_Body::Bind_Shader_Resources()
{
	for (auto& pShaderCom : m_pShaderCom)
		pShaderCom->Begin();

	if (FAILED(__super::Bind_VertexShader(0)))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Light_PixelShader(0, ETOUI(P_CB_SLOT::LIGHT))))
		return E_FAIL;

	return S_OK;
}

HRESULT CVerso_Body::Release_Shader_Resources()
{
	for (auto& pShaderCom : m_pShaderCom)
		pShaderCom->End();

	return S_OK;
}

shared_ptr<CVerso_Body> CVerso_Body::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto    pInstance = shared_ptr<CVerso_Body>(new CVerso_Body(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CVerso_Body");
		pInstance.reset();
	}

	return pInstance;
}


shared_ptr<CPrototype> CVerso_Body::Clone(void* pArg)
{
	auto    pInstance = shared_ptr<CVerso_Body>(new CVerso_Body(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CVerso_Body");
		pInstance.reset();
	}

	return pInstance;
}