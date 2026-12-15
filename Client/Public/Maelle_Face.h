#pragma once

#include "Client_Defines.h"
#include "PartObject.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
NS_END

NS_BEGIN(Client)

class CMaelle_Face final : public CPartObject
{
public:
	typedef struct tagBodyDesc : public CPartObject::PARTOBJECT_DESC
	{
		uint32_t* pParentState = { nullptr };
		shared_ptr<CModel> pLeaderModel = { nullptr };
	}MAELLE_FACE_DESC;
private:
	CMaelle_Face(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CMaelle_Face() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:

	shared_ptr<CModel>				m_pModelCom = { nullptr };
	shared_ptr<CShader>				m_pShaderCom[ETOUI(SHADER::END)] = { nullptr };
	uint32_t* m_pParentState = { nullptr };

private:
	HRESULT Ready_Components();
	HRESULT Bind_Shader_Resources();
	HRESULT Release_Shader_Resources();

public:
	static shared_ptr<CMaelle_Face> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
