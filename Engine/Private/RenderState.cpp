#include "RenderState.h"

CRenderState::CRenderState(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : m_pDevice { pDevice }
    , m_pContext { pContext } 
{
}

HRESULT CRenderState::Initialize()
{
    if (FAILED(Add_RasterizerState(g_strRSTag_Default, g_RSDefault)))
        return E_FAIL;

    if (FAILED(Add_RasterizerState(g_strRSTag_Wireframe, g_RSWireframe)))
        return E_FAIL;

    if (FAILED(Add_RasterizerState(g_strRSTag_NoCull, g_RSNoCull)))
        return E_FAIL;

    if (FAILED(Add_DepthStencilState(g_strDSSTag_Default, g_DSSDefault)))
        return E_FAIL;

    if (FAILED(Add_DepthStencilState(g_strDSSTag_NonZ, g_DSSNonZ)))
        return E_FAIL;
    if (FAILED(Add_BlendState(g_strBSTag_AlphaBlend, g_BSAlphaBlend)))
        return E_FAIL;
    if (FAILED(Add_BlendState(g_strBSTag_Default, g_BSDefault)))
        return E_FAIL;

  

    return S_OK;
}

HRESULT CRenderState::Add_RasterizerState(const wstring_t& strRenderStateTag, const D3D11_RASTERIZER_DESC& Desc)
{
    if (nullptr != Find_RenderState(strRenderStateTag))
        return E_FAIL;

    ComPtr<ID3D11RasterizerState>       pRenderState = { nullptr };

    if (FAILED(m_pDevice->CreateRasterizerState(&Desc, &pRenderState)))
        return E_FAIL;

    m_RenderStates.emplace(strRenderStateTag, pRenderState);

    return S_OK;
}

HRESULT CRenderState::Add_DepthStencilState(const wstring_t& strRenderStateTag, const D3D11_DEPTH_STENCIL_DESC& Desc)
{
    if (nullptr != Find_RenderState(strRenderStateTag))
        return E_FAIL;

    ComPtr<ID3D11DepthStencilState>       pRenderState = { nullptr };

    if (FAILED(m_pDevice->CreateDepthStencilState(&Desc, &pRenderState)))
        return E_FAIL;

    m_RenderStates.emplace(strRenderStateTag, pRenderState);

    return S_OK;
}

HRESULT CRenderState::Add_BlendState(const wstring_t& strRenderStateTag, const D3D11_BLEND_DESC& Desc)
{
    if (nullptr != Find_RenderState(strRenderStateTag))
        return E_FAIL;

    ComPtr<ID3D11BlendState>       pRenderState = { nullptr };

    if (FAILED(m_pDevice->CreateBlendState(&Desc, &pRenderState)))
        return E_FAIL;

    m_RenderStates.emplace(strRenderStateTag, pRenderState);

    return S_OK;
}


HRESULT CRenderState::Bind_RenderState(RENDERSTATE eState, const wstring_t& strRenderStateTag)
{   
    auto    pRenderState = Find_RenderState(strRenderStateTag);
    if (nullptr == pRenderState)
        return E_FAIL;


  

    switch (eState)
    {
        case RENDERSTATE::RASTERIZER: 
        {
            ComPtr<ID3D11RasterizerState>       pRS = { nullptr };

            if (FAILED(pRenderState.As(&pRS)))
                return E_FAIL;

            m_pContext->RSSetState(pRS.Get());

            break;
        }
        case RENDERSTATE::DEPTH_STENCIL:
        {
            ComPtr<ID3D11DepthStencilState>       pDSS = { nullptr };

            if (FAILED(pRenderState.As(&pDSS)))
                return E_FAIL;

            m_pContext->OMSetDepthStencilState(pDSS.Get(), 0);

            break;
        }
        case RENDERSTATE::BLEND:
        {
            ComPtr<ID3D11BlendState>       pBS = { nullptr };

            if (FAILED(pRenderState.As(&pBS)))
                return E_FAIL;

            f32_t       fFactor[4] = {};

            m_pContext->OMSetBlendState(pBS.Get(), fFactor, 0xffffffff);

            break;
        }
    }


    return S_OK;
}

ComPtr<IUnknown> CRenderState::Find_RenderState(const wstring_t& strRenderStateTag)
{
    auto    iter = m_RenderStates.find(strRenderStateTag);
    if (iter == m_RenderStates.end())
        return nullptr;

    return iter->second;   
}

unique_ptr<CRenderState> CRenderState::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto    pInstance = unique_ptr<CRenderState>(new CRenderState(pDevice, pContext));

    if (FAILED(pInstance->Initialize()))
    {
        MSG_BOX("Failed to Created : CRenderState");
        pInstance.reset();
    }

    return pInstance;
}
