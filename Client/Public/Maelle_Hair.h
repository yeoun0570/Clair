#pragma once
#pragma once

#include "Client_Defines.h"
#include "PartObject.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
NS_END

NS_BEGIN(Client)

class CMaelle_Hair final : public CPartObject
{
public:
	typedef struct tagBodyDesc : public CPartObject::PARTOBJECT_DESC
	{
		uint32_t* pParentState = { nullptr };
		shared_ptr<CModel> pLeaderModel = { nullptr };

	}MAELLE_HAIR_DESC;
private:
	CMaelle_Hair(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CMaelle_Hair() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	HRESULT Change_Model(const wstring_t& strModelPrototypeTag);

private:

	shared_ptr<CModel>				m_pModelCom = { nullptr };
	shared_ptr<CShader>				m_pShaderCom[ETOUI(SHADER::END)] = { nullptr };
	uint32_t* m_pParentState = { nullptr };

	shared_ptr<CModel>				m_pLeaderModel = { nullptr };	/* 교체할 때 다시 연결하려고 기억해 둔다 */
	wstring_t						m_strModelTag;					/* 지금 쓰고 있는 모델 원형 태그 */

private:
	HRESULT Ready_Components();
	HRESULT Bind_Shader_Resources();
	HRESULT Release_Shader_Resources();

public:
	static shared_ptr<CMaelle_Hair> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END

