#pragma once


#include "Client_Defines.h"
#include "ContainerObject.h"

NS_BEGIN(Client)

class CVerso final : public CContainerObject
{
public:
	enum STATE {
		IDLE = 0x00000001,
		WALK = 0x00000002,
		ATTACK = 0x00000004,
	};
private:
	CVerso(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CVerso() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	uint32_t				m_iState = { };

private:
	HRESULT Ready_Components();
	HRESULT Ready_PartObjects();
	HRESULT Bind_Shader_Resources();
	HRESULT Release_Shader_Resources();

public:
	static shared_ptr<CVerso> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END