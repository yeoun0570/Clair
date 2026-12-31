#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CRenderState final 
{
private:
	CRenderState(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	~CRenderState() = default;

public:
	HRESULT Initialize();
	HRESULT Add_RasterizerState(const wstring_t& strRenderStateTag, const D3D11_RASTERIZER_DESC& Desc);
	HRESULT Add_DepthStencilState(const wstring_t& strRenderStateTag, const D3D11_DEPTH_STENCIL_DESC& Desc);
	HRESULT Add_BlendState(const wstring_t& strRenderStateTag, const D3D11_BLEND_DESC& Desc);

public:
	HRESULT Bind_RenderState(RENDERSTATE eState, const wstring_t& strRenderStateTag);

private:
	ComPtr<ID3D11Device>			m_pDevice = { nullptr };
	ComPtr<ID3D11DeviceContext>		m_pContext = { nullptr };
private:
	map<const wstring_t, ComPtr<IUnknown>>			m_RenderStates;

private:
	ComPtr<IUnknown> Find_RenderState(const wstring_t& strRenderStateTag);

public:
	static unique_ptr<CRenderState> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

};

NS_END