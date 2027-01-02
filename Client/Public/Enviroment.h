#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
NS_END

NS_BEGIN(Client)

class CEnviroment final : public CGameObject
{
public:
	typedef struct tagTerrainDesc : public CGameObject::GAMEOBJECT_DESC
	{		

	}TERRAIN_DESC;
private:
	CEnviroment(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CEnviroment() = default;

public:
	virtual HRESULT Initialize_Prototype(const char_t* pModelTag);
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	wstring_t						m_strModelTag;
	shared_ptr<CModel>				m_pModelCom = { nullptr };
	shared_ptr<CShader>				m_pShaderCom[ETOUI(SHADER::END)] = { nullptr };
	
	
	BoundingBox						m_LocalBox; /* 충돌체 크기 */


private:
	HRESULT Ready_Components();
	HRESULT Bind_Shader_Resources();
	HRESULT Release_Shader_Resources();
	HRESULT Begin_RenderState();
	HRESULT End_RenderState();

public:
	static shared_ptr<CEnviroment> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pModelTag);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
