#include "PartObject.h"

#include "GameInstance.h"

CPartObject::CPartObject(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject{ pDevice, pContext }
{
}

HRESULT CPartObject::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CPartObject::Initialize(void* pArg)
{
	auto		pDesc = static_cast<PARTOBJECT_DESC*>(pArg);
	m_pParentTransformCom = pDesc->pParentTransformCom;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;


	m_pCB = CConstantBuffer::Create(m_pDevice, m_pContext, &m_CombinedWorldMatrix, sizeof m_CombinedWorldMatrix);
	if (nullptr == m_pCB)
		return E_FAIL;

	return S_OK;
}

void CPartObject::Priority_Update(f32_t fTimeDelta)
{

}

void CPartObject::Update(f32_t fTimeDelta)
{

}

void CPartObject::Late_Update(f32_t fTimeDelta)
{

}

HRESULT CPartObject::Render()
{
	return S_OK;
}

void CPartObject::Compute_CombinedWorldMatrix(fmatrix_t ChildMatrix)
{
	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		ChildMatrix * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
}

HRESULT CPartObject::Bind_VertexShader(uint32_t iSlot)
{
	m_pCB->Update(&m_CombinedWorldMatrix, sizeof m_CombinedWorldMatrix);

	m_pCB->Bind_VertexShader(iSlot);

	return S_OK;
}

