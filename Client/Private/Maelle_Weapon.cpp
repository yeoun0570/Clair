#include "Maelle_Weapon.h"

#include "GameInstance.h"
#include "Maelle.h"

CMaelle_Weapon::CMaelle_Weapon(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CPartObject{ pDevice, pContext }
{
}

HRESULT CMaelle_Weapon::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CMaelle_Weapon::Initialize(void* pArg)
{
	auto		pDesc = static_cast<CMaelle_Weapon::MAELLE_WEAPON_DESC*>(pArg);

	m_pParentState = pDesc->pParentState;
	m_pSocketMatrix = pDesc->pSocketMatrix;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_pTransformCom->SetUp_Scale(0.1f, 0.1f, 0.1f);
	m_pTransformCom->Rotation(0.f, 90.f, 0.f);
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(0.f, 0.f, 0.f, 1.f));

	return S_OK;
}

void CMaelle_Weapon::Priority_Update(f32_t fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CMaelle_Weapon::Update(f32_t fTimeDelta)
{
	__super::Update(fTimeDelta);

	matrix_t		SocketMatrix = XMLoadFloat4x4(m_pSocketMatrix);
	for (uint32_t i = 0; i < 3; i++)
		SocketMatrix.r[i] = XMVector3Normalize(SocketMatrix.r[i]);


	matrix_t		ChildMatrix = XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * SocketMatrix;

	__super::Compute_CombinedWorldMatrix(ChildMatrix);

}

void CMaelle_Weapon::Late_Update(f32_t fTimeDelta)
{
	__super::Late_Update(fTimeDelta);


	CGameInstance::Get().Add_RenderGroup(RENDERGROUP::NONBLEND, dynamic_pointer_cast<CGameObject>(shared_from_this()));

}

HRESULT CMaelle_Weapon::Render()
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

		m_pModelCom->Render(i);
	}


	if (FAILED(Release_Shader_Resources()))
		return E_FAIL;


	return S_OK;
}

HRESULT CMaelle_Weapon::Ready_Components()
{
	/* 테스트용 무기 추후 변경 필요 */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_ForkLift"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VertexShader_Mesh"),
		TEXT("Com_VS"), m_pShaderCom[ETOUI(SHADER::VERTEX)])))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_PixelShader_Mesh"),
		TEXT("Com_PS"), m_pShaderCom[ETOUI(SHADER::PIXEL)])))
		return E_FAIL;

	return S_OK;
}

HRESULT CMaelle_Weapon::Bind_Shader_Resources()
{
	for (auto& pShaderCom : m_pShaderCom)
		pShaderCom->Begin();

	if (FAILED(__super::Bind_VertexShader(0)))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Light_PixelShader(0, ETOUI(P_CB_SLOT::LIGHT))))
		return E_FAIL;

	return S_OK;
}

HRESULT CMaelle_Weapon::Release_Shader_Resources()
{
	for (auto& pShaderCom : m_pShaderCom)
		pShaderCom->End();

	return S_OK;
}

shared_ptr<CMaelle_Weapon> CMaelle_Weapon::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto    pInstance = shared_ptr<CMaelle_Weapon>(new CMaelle_Weapon(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CMaelle_Weapon");
		pInstance.reset();
	}

	return pInstance;
}


shared_ptr<CPrototype> CMaelle_Weapon::Clone(void* pArg)
{
	auto    pInstance = shared_ptr<CMaelle_Weapon>(new CMaelle_Weapon(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CMaelle_Weapon");
		pInstance.reset();
	}

	return pInstance;
}