#pragma once

#include "Editor_Defines.h"
#include "Engine_Defines.h"

NS_BEGIN(Editor)

class CEditorApp final
{
private:
	CEditorApp();
public:
	~CEditorApp();

public:
	HRESULT Initialize();
	void Update(f32_t fTimeDelta);
	HRESULT Render();

private:
	ComPtr<ID3D11Device>			m_pDevice = { nullptr };
	ComPtr<ID3D11DeviceContext>		m_pContext = { nullptr };

private:
	bool_t		m_isImGuiReady = { false };

private:
	HRESULT Start_Level();
	HRESULT Ready_Prototypes();
	HRESULT Ready_ImGui();

public:
	static unique_ptr<CEditorApp> Create();
};

NS_END