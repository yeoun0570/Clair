#pragma once


#include "Client_Defines.h"
#include "ContainerObject.h"

NS_BEGIN(Engine)
class CModel;
NS_END

NS_BEGIN(Client)

class CMaelle final : public CContainerObject
{
public:
	enum STATE {
		IDLE = 0x00000001,
		WALK = 0x00000002,
		ATTACK = 0x00000004,
	};
private:
	CMaelle(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CMaelle() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;


public:
	HRESULT Change_Outfit(const wstring_t& strModelPrototypeTag);
	HRESULT Change_Hair(const wstring_t& strModelPrototypeTag);

private:
	uint32_t				m_iState = { };
	shared_ptr<CModel>		m_pSkeletonCom = { nullptr };	/* 리더 : 애니메이션은 여기서만 재생 */

private:
	HRESULT Ready_Components();
	HRESULT Ready_Animations();
	HRESULT Ready_PartObjects();
	HRESULT Bind_Shader_Resources();
	HRESULT Release_Shader_Resources();

public:
	static shared_ptr<CMaelle> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END