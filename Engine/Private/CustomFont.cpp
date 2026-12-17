#include "CustomFont.h"

CCustomFont::CCustomFont(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : m_pDevice { pDevice }
    , m_pContext { pContext }
{
}

HRESULT CCustomFont::Initialize(const wchar_t* pFontFilePath)
{
    m_pBatch = make_shared<SpriteBatch>(m_pContext.Get());
    if (nullptr == m_pBatch)
        return E_FAIL;

    m_pFont = make_shared<SpriteFont>(m_pDevice.Get(), pFontFilePath);
    if (nullptr == m_pFont)
        return E_FAIL;

	return S_OK;
}

void CCustomFont::Render(const wchar_t* pText, fvector_t vPosition, fvector_t vColor, f32_t fRotation, fvector_t vOrigin, fvector_t vScale)
{
    m_pBatch->Begin();

    m_pFont->DrawString(m_pBatch.get(), pText, vPosition, vColor, fRotation, vOrigin, vScale);

    m_pBatch->End();
}


shared_ptr<CCustomFont> CCustomFont::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const wchar_t* pFontFilePath)
{
    auto    pInstance = shared_ptr<CCustomFont>(new CCustomFont(pDevice, pContext));

    if (FAILED(pInstance->Initialize(pFontFilePath)))
    {
        MSG_BOX("Failed to Created : CCustomFont");
        pInstance.reset();
    }

    return pInstance;
}