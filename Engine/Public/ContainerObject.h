#pragma once

/* 여러개의 파츠들을 보관한다. */
/* 파츠들의 업데이트를 호출해둔다. */


#include "GameObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CContainerObject abstract : public CGameObject
{
public:
	typedef struct tagContainerObjectDesc : public CGameObject::GAMEOBJECT_DESC
	{

	}CONTAINEROBJECT_DESC;
protected:
	CContainerObject(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CContainerObject() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta)override;
	virtual void Update(f32_t fTimeDelta)override;
	virtual void Late_Update(f32_t fTimeDelta)override;
	virtual HRESULT Render()override;

protected:
	map<const wstring_t, shared_ptr<class CPartObject>>		m_PartObjects;

protected:
	shared_ptr<class CPartObject> Find_PartObject(const wstring_t&);
	HRESULT Add_PartObject(uint32_t iPrototypeLevelIndex, const wstring_t& strPrototypeTag, const wstring_t& strPartTag, void* pArg);
public:
	virtual shared_ptr<CPrototype> Clone(void* pArg) = 0;
};

NS_END