#include "Maelle.h"

#include "GameInstance.h"
#include "Maelle_Body.h"
#include "Maelle_Face.h"
#include "Maelle_Hair.h"
#include "Maelle_Weapon.h"

CMaelle::CMaelle(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CContainerObject{ pDevice, pContext }
{
}

HRESULT CMaelle::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CMaelle::Initialize(void* pArg)
{
	CMaelle::CONTAINEROBJECT_DESC	Desc{};
	Desc.fSpeedPerSec = 10.f;
	Desc.fRotationDegreePerSec = 180.f;

	if (FAILED(__super::Initialize(&Desc)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (FAILED(Ready_Animations()))
		return E_FAIL;

	if (FAILED(Ready_PartObjects()))
		return E_FAIL;

	return S_OK;
}

void CMaelle::Priority_Update(f32_t fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CMaelle::Update(f32_t fTimeDelta)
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

	if (m_iState & STATE::IDLE)
		m_pSkeletonCom->Set_Animation(TEXT("Idle"), true);

	if (m_iState & STATE::WALK)
		m_pSkeletonCom->Set_Animation(TEXT("Sprint_V2"), true);

	m_pSkeletonCom->Play_Animation(fTimeDelta);



	/* 교체 테스트 (임시) */
	if (GetKeyState('1') & 0x8000)
		Change_Outfit(TEXT("Prototype_Component_Model_Maelle_Body_Default"));
	if (GetKeyState('2') & 0x8000)
		Change_Outfit(TEXT("Prototype_Component_Model_Maelle_Body_Bikini"));
	if (GetKeyState('3') & 0x8000)
		Change_Hair(TEXT("Prototype_Component_Model_Maelle_Hair_Default"));
	if (GetKeyState('4') & 0x8000)
		Change_Hair(TEXT("Prototype_Component_Model_Maelle_Hair_Clea"));

	__super::Update(fTimeDelta);


}

void CMaelle::Late_Update(f32_t fTimeDelta)
{
	__super::Late_Update(fTimeDelta);

}

HRESULT CMaelle::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;



	return S_OK;
}


HRESULT CMaelle::Change_Outfit(const wstring_t& strModelPrototypeTag)
{
	auto	pBody = dynamic_pointer_cast<CMaelle_Body>(Find_PartObject(TEXT("Part_Maelle_Body")));
	if (nullptr == pBody)
		return E_FAIL;

	return pBody->Change_Model(strModelPrototypeTag);
}

HRESULT CMaelle::Change_Hair(const wstring_t& strModelPrototypeTag)
{
	auto	pHair = dynamic_pointer_cast<CMaelle_Hair>(Find_PartObject(TEXT("Part_Maelle_Hair")));
	if (nullptr == pHair)
		return E_FAIL;

	return pHair->Change_Model(strModelPrototypeTag);
}

HRESULT CMaelle::Ready_Components()
{
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Maelle_Skeleton"),
		TEXT("Com_Skeleton"), m_pSkeletonCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CMaelle::Ready_Animations()
{
	/* 애니메이션 : Loader 가 준비한 원형을 복제해서, 내 모델의 뼈에 연결한다. */
	auto	pIdle = dynamic_pointer_cast<CAnimation>(CGameInstance::Get().Clone_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Animation_Maelle_Idle")));
	if (FAILED(m_pSkeletonCom->Add_Animation(TEXT("Idle"), pIdle)))
		return E_FAIL;

	auto	pSprintV2 = dynamic_pointer_cast<CAnimation>(CGameInstance::Get().Clone_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Animation_Maelle_Sprint_V2")));
	if (FAILED(m_pSkeletonCom->Add_Animation(TEXT("Sprint_V2"), pSprintV2)))
		return E_FAIL;

	return S_OK;
}

HRESULT CMaelle::Ready_PartObjects()
{
	CMaelle_Body::MAELLE_BODY_DESC		BodyDesc{};
	BodyDesc.pParentTransformCom = m_pTransformCom;
	BodyDesc.pParentState = &m_iState;
	BodyDesc.pLeaderModel = m_pSkeletonCom;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Maelle_Body"),
		TEXT("Part_Maelle_Body"), &BodyDesc)))
		return E_FAIL;

	CMaelle_Face::MAELLE_FACE_DESC		FaceDesc{};
	FaceDesc.pParentTransformCom = m_pTransformCom;
	FaceDesc.pParentState = &m_iState;
	FaceDesc.pLeaderModel = m_pSkeletonCom;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Maelle_Face"),
		TEXT("Part_Maelle_Face"), &FaceDesc)))
		return E_FAIL;

	CMaelle_Hair::MAELLE_HAIR_DESC		HairDesc{};
	HairDesc.pParentTransformCom = m_pTransformCom;
	HairDesc.pParentState = &m_iState;
	HairDesc.pLeaderModel = m_pSkeletonCom;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Maelle_Hair"),
		TEXT("Part_Maelle_Hair"), &HairDesc)))
		return E_FAIL;

	CMaelle_Weapon::MAELLE_WEAPON_DESC		WeaponDesc{};
	WeaponDesc.pParentTransformCom = m_pTransformCom;
	WeaponDesc.pParentState = &m_iState;
	WeaponDesc.pSocketMatrix = m_pSkeletonCom->Get_CombinedTransformationMatrix("weapon_r");
	//WeaponDesc.pSocketMatrix = m_pSkeletonCom->Get_CombinedTransformationMatrix("weapon_l");

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Maelle_Weapon"),
		TEXT("Part_Maelle_Weapon"), &WeaponDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CMaelle::Bind_Shader_Resources()
{

	return S_OK;
}

HRESULT CMaelle::Release_Shader_Resources()
{

	return S_OK;
}

shared_ptr<CMaelle> CMaelle::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto    pInstance = shared_ptr<CMaelle>(new CMaelle(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CMaelle");
		pInstance.reset();
	}

	return pInstance;
}


shared_ptr<CPrototype> CMaelle::Clone(void* pArg)
{
	auto    pInstance = shared_ptr<CMaelle>(new CMaelle(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CMaelle");
		pInstance.reset();
	}

	return pInstance;
}