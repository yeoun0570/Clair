#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CCustomFont final
{
private:
	CCustomFont(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	~CCustomFont() = default;

public:
	HRESULT Initialize(const wchar_t* pFontFilePath);
	void Render(const wchar_t* pText, fvector_t vPosition, fvector_t vColor, f32_t fRotation, fvector_t vOrigin, fvector_t vScale);

private:
	ComPtr<ID3D11Device>			m_pDevice = { nullptr };
	ComPtr<ID3D11DeviceContext>		m_pContext = { nullptr };

private:
	shared_ptr<SpriteBatch>		m_pBatch;
	shared_ptr<SpriteFont>		m_pFont;

public:
	static shared_ptr<CCustomFont> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const wchar_t* pFontFilePath);
};

NS_END