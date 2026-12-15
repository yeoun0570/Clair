#include "Verso.h"

#include "GameInstance.h"
#include "Verso_Body.h"
#include "Verso_Face.h"
#include "Verso_Hair.h"

CVerso::CVerso(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CContainerObject{ pDevice, pContext }
{
}

HRESULT CVerso::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CVerso::Initialize(void* pArg)
{
	CVerso::CONTAINEROBJECT_DESC	Desc{};
	Desc.fSpeedPerSec = 10.f;
	Desc.fRotationDegreePerSec = 180.f;

	if (FAILED(__super::Initialize(&Desc)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (FAILED(Ready_PartObjects()))
		return E_FAIL;

	return S_OK;
}

void CVerso::Priority_Update(f32_t fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CVerso::Update(f32_t fTimeDelta)
{

	if (GetKeyState(VK_LEFT) & 0x8000)
	{
		m_pTransformCom->Turn(fTimeDelta * -1.f, false, true);
	}
	if (GetKeyState(VK_RIGHT) & 0x8000)
	{
		m_pTransformCom->Turn(fTimeDelta, false, true);
	}
	if (GetKeyState(VK_DOWN) & 0x8000)
	{
		m_pTransformCom->Go_Backward(fTimeDelta);
	}

	if (GetKeyState(VK_UP) & 0x8000)
	{
		m_pTransformCom->Go_Straight(fTimeDelta);

		if (m_iState & STATE::IDLE)
			m_iState ^= STATE::IDLE;

		m_iState |= STATE::WALK;
	}
	else
	{
		if (m_iState & STATE::WALK)
			m_iState ^= STATE::WALK;

		m_iState |= STATE::IDLE;
	}


	__super::Update(fTimeDelta);


}

void CVerso::Late_Update(f32_t fTimeDelta)
{
	__super::Late_Update(fTimeDelta);

}

HRESULT CVerso::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;



	return S_OK;
}

HRESULT CVerso::Ready_Components()
{

	return S_OK;
}

HRESULT CVerso::Ready_PartObjects()
{
	CVerso_Body::BODY_DESC		BodyDesc{};
	BodyDesc.pParentTransformCom = m_pTransformCom;
	BodyDesc.pParentState = &m_iState;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Body_Verso"),
		TEXT("Part_Body"), &BodyDesc)))
		return E_FAIL;

	CVerso_Face::FACE_DESC		FaceDesc{};
	FaceDesc.pParentTransformCom = m_pTransformCom;
	FaceDesc.pParentState = &m_iState;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Face_Verso"),
		TEXT("Part_Face"), &FaceDesc)))
		return E_FAIL;

	CVerso_Hair::HAIR_DESC		HairDesc{};
	HairDesc.pParentTransformCom = m_pTransformCom;
	HairDesc.pParentState = &m_iState;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Hair_Verso"),
		TEXT("Part_Hair"), &HairDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CVerso::Bind_Shader_Resources()
{

	return S_OK;
}

HRESULT CVerso::Release_Shader_Resources()
{

	return S_OK;
}

shared_ptr<CVerso> CVerso::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto    pInstance = shared_ptr<CVerso>(new CVerso(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CVerso");
		pInstance.reset();
	}

	return pInstance;
}


shared_ptr<CPrototype> CVerso::Clone(void* pArg)
{
	auto    pInstance = shared_ptr<CVerso>(new CVerso(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CVerso");
		pInstance.reset();
	}

	return pInstance;
}