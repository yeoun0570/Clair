#include "Sky.h"

#include "GameInstance.h"

CSky::CSky(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext }
{
}

HRESULT CSky::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CSky::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	return S_OK;
}

void CSky::Priority_Update(f32_t fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CSky::Update(f32_t fTimeDelta)
{
	__super::Update(fTimeDelta);


}

void CSky::Late_Update(f32_t fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	m_pTransformCom->Set_State(STATE::POSITION,
		XMLoadFloat4(CGameInstance::Get().Get_CamPosition()));

	CGameInstance::Get().Add_RenderGroup(RENDERGROUP::PRIORITY, dynamic_pointer_cast<CGameObject>(shared_from_this()));

}

HRESULT CSky::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

	if (FAILED(Bind_Shader_Resources()))
		return E_FAIL;

	if (FAILED(Begin_RenderState()))
		return E_FAIL;	

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	if (FAILED(Release_Shader_Resources()))
		return E_FAIL;

	if (FAILED(End_RenderState()))
		return E_FAIL;

	return S_OK;
}

HRESULT CSky::Ready_Components()
{
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Sky"),
		TEXT("Com_Texture"), m_pTextureCom)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VIBuffer_Cube"),
		TEXT("Com_VIBuffer"), m_pVIBufferCom)))
		return E_FAIL;	

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VertexShader_Cube"),
		TEXT("Com_VS"), m_pShaderCom[ETOUI(SHADER::VERTEX)])))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_PixelShader_Cube"),
		TEXT("Com_PS"), m_pShaderCom[ETOUI(SHADER::PIXEL)])))
		return E_FAIL;

	return S_OK;
}

HRESULT CSky::Begin_RenderState()
{

	if (FAILED(CGameInstance::Get().Bind_RenderState(RENDERSTATE::RASTERIZER, g_strRSTag_NoCull)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_RenderState(RENDERSTATE::DEPTH_STENCIL, g_strDSSTag_NonZ)))
		return E_FAIL;
	return S_OK;
}

HRESULT CSky::End_RenderState()
{

	if (FAILED(CGameInstance::Get().Bind_RenderState(RENDERSTATE::RASTERIZER, g_strRSTag_Default)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_RenderState(RENDERSTATE::DEPTH_STENCIL, g_strDSSTag_Default)))
		return E_FAIL;

	return S_OK;
}

HRESULT CSky::Bind_Shader_Resources()
{
	for (auto& pShaderCom : m_pShaderCom)
		pShaderCom->Begin();

	if (FAILED(m_pTransformCom->Bind_VertexShader(0)))
		return E_FAIL;

	if (FAILED(m_pTextureCom->Bind_PixelShader(0)))
		return E_FAIL;	

	if (FAILED(CGameInstance::Get().Bind_Light_PixelShader(0, ETOUI(P_CB_SLOT::LIGHT))))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Begin()))
		return E_FAIL;



	return S_OK;
}

HRESULT CSky::Release_Shader_Resources()
{
	if (FAILED(m_pVIBufferCom->End()))
		return E_FAIL;

	for (auto& pShaderCom : m_pShaderCom)
		pShaderCom->End();

	return S_OK;
}

shared_ptr<CSky> CSky::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto    pInstance = shared_ptr<CSky>(new CSky(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CSky");
		pInstance.reset();
	}

	return pInstance;
}


shared_ptr<CPrototype> CSky::Clone(void* pArg)
{
	auto    pInstance = shared_ptr<CSky>(new CSky(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CSky");
		pInstance.reset();
	}

	return pInstance;
}