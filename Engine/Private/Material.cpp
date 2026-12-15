#include "Material.h"

CMaterial::CMaterial(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : m_pDevice { pDevice }
    , m_pContext { pContext }
{
}

HRESULT CMaterial::Initialize(HANDLE hFile)
{
    for (uint32_t i = 0; i < AI_TEXTURE_TYPE_MAX; i++)
    {
        uint32_t    iNumTextures = {};
        if (!Read(hFile, iNumTextures))
            return E_FAIL;

        for (uint32_t j = 0; j < iNumTextures; j++)
        {
            char_t      szFullPath[MAX_PATH] = { "" };
            if (!Read_Name(hFile, szFullPath))
                return E_FAIL;

            /* 확장자만 추출 */
            char_t      szEXT[MAX_PATH] = { "" };
            _splitpath_s(szFullPath, nullptr, 0, nullptr, 0, nullptr, 0, szEXT, MAX_PATH);

            wchar_t     szPerfectPath[MAX_PATH] = { TEXT("") };
            MultiByteToWideChar(CP_ACP, 0, szFullPath, static_cast<int>(strlen(szFullPath)), szPerfectPath, MAX_PATH);

            HRESULT     hr = {};
            ComPtr<ID3D11ShaderResourceView>    pSRV = { nullptr };

            if (0 == strcmp(szEXT, ".dds"))
                hr = CreateDDSTextureFromFile(m_pDevice.Get(), szPerfectPath, nullptr, &pSRV);
            else if (0 == strcmp(szEXT, ".tga"))
                hr = E_FAIL;
            else
                hr = CreateWICTextureFromFile(m_pDevice.Get(), szPerfectPath, nullptr, &pSRV);

            if (FAILED(hr))
                return E_FAIL;

            m_Materials[i].push_back(pSRV);
        }
    }

    return S_OK;
}

HRESULT CMaterial::Bind_PixelShader(aiTextureType eMaterialType, uint32_t iIndex, uint32_t iSlot)
{
    if (iIndex >= m_Materials[eMaterialType].size())
        return E_FAIL;

    m_pContext->PSSetShaderResources(iSlot, 1, m_Materials[eMaterialType][iIndex].GetAddressOf());
    
    return S_OK;
}

shared_ptr<CMaterial> CMaterial::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, HANDLE hFile)
{
    auto    pInstance = shared_ptr<CMaterial>(new CMaterial(pDevice, pContext));

    if (FAILED(pInstance->Initialize(hFile)))
    {
        MSG_BOX("Failed to Created : CMaterial");
        pInstance.reset();
    }

    return pInstance;
}