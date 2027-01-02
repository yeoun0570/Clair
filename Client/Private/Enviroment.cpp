#include "Enviroment.h"

#include "GameInstance.h"

CEnviroment::CEnviroment(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext }
{
}

HRESULT CEnviroment::Initialize_Prototype(const char_t* pModelTag)
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	m_strModelTag = pModelTag;
	return S_OK;
}

HRESULT CEnviroment::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	return S_OK;
}

void CEnviroment::Priority_Update(f32_t fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEnviroment::Update(f32_t fTimeDelta)
{
	__super::Update(fTimeDelta);

	//if (false == m_pModelCom->Play_Animation(fTimeDelta))
	//	int a = 10;


}

void CEnviroment::Late_Update(f32_t fTimeDelta)
{
	__super::Late_Update(fTimeDelta);


	CGameInstance::Get().Add_RenderGroup(RENDERGROUP::NONBLEND, dynamic_pointer_cast<CGameObject>(shared_from_this()));

}

HRESULT CEnviroment::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

	if (FAILED(Bind_Shader_Resources()))
		return E_FAIL;

	if (FAILED(Begin_RenderState()))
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

	if (FAILED(End_RenderState()))
		return E_FAIL;

	if (FAILED(Release_Shader_Resources()))
		return E_FAIL;


	return S_OK;
}

HRESULT CEnviroment::Ready_Components()
{
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), m_strModelTag.c_str(),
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

HRESULT CEnviroment::Bind_Shader_Resources()
{
	for (auto& pShaderCom : m_pShaderCom)
		pShaderCom->Begin();

	if (FAILED(m_pTransformCom->Bind_VertexShader(0)))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Light_PixelShader(0, ETOUI(P_CB_SLOT::LIGHT))))
		return E_FAIL;

	return S_OK;
}

HRESULT CEnviroment::Release_Shader_Resources()
{
	for (auto& pShaderCom : m_pShaderCom)
		pShaderCom->End();

	return S_OK;
}

HRESULT CEnviroment::Begin_RenderState()
{
	if (FAILED(CGameInstance::Get().Bind_RenderState(RENDERSTATE::BLEND,
		g_strBSTag_AlphaBlend)))
		return E_FAIL;

	return S_OK;
}

HRESULT CEnviroment::End_RenderState()
{
	if (FAILED(CGameInstance::Get().Bind_RenderState(RENDERSTATE::BLEND,
		g_strBSTag_Default)))
		return E_FAIL;

	return S_OK;
}

shared_ptr<CEnviroment> CEnviroment::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pModelTag)
{
	auto    pInstance = shared_ptr<CEnviroment>(new CEnviroment(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype(pModelTag)))
	{
		MSG_BOX("Failed to Created : CEnviroment");
		pInstance.reset();
	}

	return pInstance;
}


shared_ptr<CPrototype> CEnviroment::Clone(void* pArg)
{
	auto    pInstance = shared_ptr<CEnviroment>(new CEnviroment(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEnviroment");
		pInstance.reset();
	}

	return pInstance;
}