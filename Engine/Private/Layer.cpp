#include "Layer.h"

CLayer::CLayer()
{
}

HRESULT CLayer::Add_GameObject(shared_ptr<CGameObject> pGameObject)
{
	if (nullptr == pGameObject)
		return E_FAIL;

	m_GameObjects.push_back(pGameObject);

	return S_OK;
}

void CLayer::Priority_Update(f32_t fTimeDelta)
{
	/* 죽은 오브젝트를 목록에서 뺀다 (목록을 돌기 전이라 안전하다) */
	m_GameObjects.remove_if([](const shared_ptr<CGameObject>& pGameObject)->bool_t {
		return nullptr != pGameObject && true == pGameObject->Is_Dead();
		});


	for (auto& pGameObject : m_GameObjects)
	{
		if (nullptr != pGameObject)
			pGameObject->Priority_Update(fTimeDelta);
	}
}

void CLayer::Update(f32_t fTimeDelta)
{
	for (auto& pGameObject : m_GameObjects)
	{
		if (nullptr != pGameObject)
			pGameObject->Update(fTimeDelta);
	}
}

void CLayer::Late_Update(f32_t fTimeDelta)
{
	for (auto& pGameObject : m_GameObjects)
	{
		if (nullptr != pGameObject)
			pGameObject->Late_Update(fTimeDelta);
	}
}

shared_ptr<CLayer> CLayer::Create()
{
	return shared_ptr<CLayer>(new CLayer);
}
