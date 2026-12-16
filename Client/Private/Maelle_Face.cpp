#include "Maelle_Face.h"

#include "GameInstance.h"
#include "Maelle.h"

CMaelle_Face::CMaelle_Face(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CPartObject{ pDevice, pContext }
{
}

HRESULT CMaelle_Face::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CMaelle_Face::Initialize(void* pArg)
{
	auto		pDesc = static_cast<CMaelle_Face::MAELLE_FACE_DESC*>(pArg);

	m_pParentState = pDesc->pParentState;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (FAILED(m_pModelCom->Bind_Leader(pDesc->pLeaderModel)))
		return E_FAIL;

	return S_OK;
}

void CMaelle_Face::Priority_Update(f32_t fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CMaelle_Face::Update(f32_t fTimeDelta)
{
	__super::Update(fTimeDelta);

	if (false == m_pModelCom->Play_Animation(fTimeDelta))
		int a = 10;

	__super::Compute_CombinedWorldMatrix(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
}

void CMaelle_Face::Late_Update(f32_t fTimeDelta)
{
	__super::Late_Update(fTimeDelta);


	CGameInstance::Get().Add_RenderGroup(RENDERGROUP::NONBLEND, dynamic_pointer_cast<CGameObject>(shared_from_this()));

}

HRESULT CMaelle_Face::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

	if (FAILED(Bind_Shader_Resources()))
		return E_FAIL;


	uint32_t iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material_PixelShader(i, aiTextureType_DIFFUSE, 0, 0)))
			continue;

		/* 눈 재질만 json 텍스처가 있다. 다른 재질은 실패해도 상관없으므로 결과를 무시한다 */
		m_pModelCom->Bind_JsonTexture_PixelShader(i, 5, 1);	/* 홍채 결 (json textures[5]) → t1 */
		m_pModelCom->Bind_JsonTexture_PixelShader(i, 6, 2);	/* 눈 색 팔레트 (json textures[6]) → t2 */

		if (FAILED(m_pModelCom->Bind_BoneMatrix_VertexShader(i, 2)))
			return E_FAIL;

		m_pModelCom->Render(i);
	}


	if (FAILED(Release_Shader_Resources()))
		return E_FAIL;


	return S_OK;
}

HRESULT CMaelle_Face::Ready_Components()
{
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Maelle_Face_Default"),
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

HRESULT CMaelle_Face::Bind_Shader_Resources()
{
	for (auto& pShaderCom : m_pShaderCom)
		pShaderCom->Begin();

	if (FAILED(__super::Bind_VertexShader(0)))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Light_PixelShader(0, ETOUI(P_CB_SLOT::LIGHT))))
		return E_FAIL;

	return S_OK;
}

HRESULT CMaelle_Face::Release_Shader_Resources()
{
	for (auto& pShaderCom : m_pShaderCom)
		pShaderCom->End();

	return S_OK;
}

shared_ptr<CMaelle_Face> CMaelle_Face::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto    pInstance = shared_ptr<CMaelle_Face>(new CMaelle_Face(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CMaelle_Face");
		pInstance.reset();
	}

	return pInstance;
}


shared_ptr<CPrototype> CMaelle_Face::Clone(void* pArg)
{
	auto    pInstance = shared_ptr<CMaelle_Face>(new CMaelle_Face(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CMaelle_Face");
		pInstance.reset();
	}

	return pInstance;
}