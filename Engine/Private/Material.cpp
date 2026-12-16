#include "Material.h"

#include "ConstantBuffer.h"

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

            ComPtr<ID3D11ShaderResourceView>    pSRV = { nullptr };
            if (FAILED(Load_Texture(szFullPath, pSRV)))
                return E_FAIL;

            m_Materials[i].push_back(pSRV);
        }
    }


    /* [json 재질 정보] Converter 의 Write_Material 과 같은 순서로 읽는다 */
    if (!Read(hFile, m_MaterialDesc.iType) ||
        !Read(hFile, m_MaterialDesc.iMode) ||
        !Read(hFile, m_MaterialDesc.fAlphaCutoff) ||
        !Read(hFile, m_MaterialDesc.fRoughness) ||
        !Read(hFile, m_MaterialDesc.fMetallic) ||
        !Read(hFile, m_MaterialDesc.fNormalStrength) ||
        !Read_Bytes(hFile, m_MaterialDesc.Params, sizeof m_MaterialDesc.Params))
        return E_FAIL;

    /* json 텍스처 경로는 지금은 보관만 한다 (불러오는 건 쓸 때) */
    uint32_t    iNumJsonTextures = {};
    if (!Read(hFile, iNumJsonTextures))
        return E_FAIL;

    for (uint32_t i = 0; i < iNumJsonTextures; ++i)
    {
        char_t      szPath[MAX_PATH] = { "" };
        if (!Read_Name(hFile, szPath))
            return E_FAIL;

        m_JsonTexturePaths.push_back(szPath);
    }

    /* 칸만 만들어 두고, 실제로 불러오는 건 Bind_JsonTexture_PixelShader 에서 */
    m_JsonTextures.resize(m_JsonTexturePaths.size());

    /* 읽은 재질 정보를 상수 버퍼로 만들어 둔다 (Bind_PixelShader 에서 PS 로 보냄) */
    m_pCB = CConstantBuffer::Create(m_pDevice, m_pContext, &m_MaterialDesc, sizeof m_MaterialDesc);
    if (nullptr == m_pCB)
        return E_FAIL;

    return S_OK;
}

HRESULT CMaterial::Bind_PixelShader(aiTextureType eMaterialType, uint32_t iIndex, uint32_t iSlot)
{
    if (iIndex >= m_Materials[eMaterialType].size())
        return E_FAIL;

    m_pContext->PSSetShaderResources(iSlot, 1, m_Materials[eMaterialType][iIndex].GetAddressOf());

    /* 텍스처와 함께 이 재질의 값도 픽셀 셰이더에 보낸다 */
    m_pCB->Bind_PixelShader(ETOUI(P_CB_SLOT::MATERIAL));
    
    return S_OK;
}

HRESULT CMaterial::Bind_JsonTexture_PixelShader(uint32_t iJsonIndex, uint32_t iSlot)
{
    /* 없는 칸이거나 json 에 경로가 비어 있으면 실패 (부르는 쪽에서 무시하면 됨) */
    if (iJsonIndex >= m_JsonTexturePaths.size() || m_JsonTexturePaths[iJsonIndex].empty())
        return E_FAIL;

    /* 처음 쓰는 텍스처면 지금 불러와서 보관한다 */
    if (nullptr == m_JsonTextures[iJsonIndex])
    {
        if (FAILED(Load_Texture(m_JsonTexturePaths[iJsonIndex].c_str(), m_JsonTextures[iJsonIndex])))
            return E_FAIL;
    }

    m_pContext->PSSetShaderResources(iSlot, 1, m_JsonTextures[iJsonIndex].GetAddressOf());

    return S_OK;
}

HRESULT CMaterial::Load_Texture(const char_t* pFullPath, ComPtr<ID3D11ShaderResourceView>& pOutSRV)
{
    /* 확장자만 추출 */
    char_t      szEXT[MAX_PATH] = { "" };
    _splitpath_s(pFullPath, nullptr, 0, nullptr, 0, nullptr, 0, szEXT, MAX_PATH);

    /* 완벽한 경로 만들기 */
    wchar_t     szPerfectPath[MAX_PATH] = { TEXT("") };
    MultiByteToWideChar(CP_ACP, 0, pFullPath, static_cast<int>(strlen(pFullPath)), szPerfectPath, MAX_PATH);

    /* 확장자에 따른 파일 로드 */
    HRESULT     hr = {};

    if (0 == strcmp(szEXT, ".dds"))
        hr = CreateDDSTextureFromFile(m_pDevice.Get(), szPerfectPath, nullptr, &pOutSRV);
    else if (0 == strcmp(szEXT, ".tga"))
        hr = E_FAIL;
    else
        hr = CreateWICTextureFromFile(m_pDevice.Get(), szPerfectPath, nullptr, &pOutSRV);

    return hr;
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