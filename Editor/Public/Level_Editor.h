#pragma once

#include "Editor_Defines.h"
#include "Level.h"

NS_BEGIN(Engine)
class CTransform;
class CVIBuffer_Terrain;
NS_END

NS_BEGIN(Editor)

class CLevel_Editor final : public CLevel
{
private:
	CLevel_Editor(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CLevel_Editor() = default;

public:
	virtual HRESULT Initialize() override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;


private:
	void	Build_ImGui();
	void	Render_ImGui();

	HRESULT Ready_Lights();
	HRESULT Ready_Layer_Camera(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_BackGround(const wstring_t& strLayerTag);

public:
	HRESULT Spawn_On_Terrain(const wstring_t& strPrototypeTag);

private:
	shared_ptr<CVIBuffer_Terrain>	m_pTerrainBufferCom = { nullptr };
	shared_ptr<CTransform>			m_pTerrainTransformCom = { nullptr };
	EDITMODE						m_eEditMode = { EDITMODE::PLACE };

public:
	static shared_ptr<CLevel_Editor> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
};

NS_END