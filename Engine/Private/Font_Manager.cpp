#include "Font_Manager.h"

#include "CustomFont.h"
#include "GameInstance.h"

CFont_Manager::CFont_Manager(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : m_pDevice { pDevice }
    , m_pContext { pContext }
{
}

HRESULT CFont_Manager::Add_Font(const wstring_t& strFontTag, const wchar_t* pFontFilePath)
{
    if (nullptr != Find_Font(strFontTag))
        return E_FAIL;

    auto        pFont = CCustomFont::Create(m_pDevice, m_pContext, pFontFilePath);
    if (nullptr == pFont)
        return E_FAIL;

    m_Fonts.emplace(strFontTag, pFont);

    return S_OK;
}

void CFont_Manager::Render(const wstring_t& strFontTag, const wchar_t* pText, fvector_t vPosition, fvector_t vColor, f32_t fRotation, fvector_t vOrigin, fvector_t vScale)
{
    auto        pFont = Find_Font(strFontTag);
    if (nullptr == pFont)
        return;

    pFont->Render(pText, vPosition, vColor, fRotation, vOrigin, vScale);

    if (FAILED(CGameInstance::Get().Bind_RenderState(RENDERSTATE::RASTERIZER,
        g_strRSTag_Default)))
        return;
    if (FAILED(CGameInstance::Get().Bind_RenderState(RENDERSTATE::DEPTH_STENCIL,
        g_strDSSTag_Default)))
        return;
    if (FAILED(CGameInstance::Get().Bind_RenderState(RENDERSTATE::BLEND,
        g_strBSTag_Default)))
        return;
}

shared_ptr<class CCustomFont> CFont_Manager::Find_Font(const wstring_t& strFontTag)
{
    auto    iter = m_Fonts.find(strFontTag);
    if (iter == m_Fonts.end())
        return nullptr;

    return iter->second;
}

unique_ptr<CFont_Manager> CFont_Manager::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    return unique_ptr<CFont_Manager>(new CFont_Manager(pDevice, pContext));
}
