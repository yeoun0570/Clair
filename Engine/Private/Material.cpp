#include "Material.h"

CMaterial::CMaterial(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : m_pDevice { pDevice }
    , m_pContext { pContext }
{
}

HRESULT CMaterial::Initialize(const aiMaterial* pAIMaterial, const char_t* pModelFilePath)
{
    for (uint32_t i = 0; i < AI_TEXTURE_TYPE_MAX; i++)
    {
        uint32_t    iNumTextures = pAIMaterial->GetTextureCount(static_cast<aiTextureType>(i));
        
        for (uint32_t j = 0; j < iNumTextures; j++)
        {
            aiString        strTextureFilePath = {};

            if (FAILED(pAIMaterial->GetTexture(static_cast<aiTextureType>(i), j, &strTextureFilePath)))
                return E_FAIL;

            char_t          szDrive[MAX_PATH] = { "" };
            char_t          szDir[MAX_PATH] = { "" };
            char_t          szTexDrive[MAX_PATH] = { "" };
            char_t          szTexDir[MAX_PATH] = { "" };
            char_t          szFileName[MAX_PATH] = { "" };
            char_t          szEXT[MAX_PATH] = { "" };

            _splitpath_s(pModelFilePath, szDrive, MAX_PATH, szDir, MAX_PATH, nullptr, 0, nullptr, 0);
            _splitpath_s(strTextureFilePath.C_Str(), szTexDrive, MAX_PATH, szTexDir, MAX_PATH, szFileName, MAX_PATH, szEXT, MAX_PATH);

            char_t          szFullPath[MAX_PATH] = { "" };

            /* 1순위 : FBX 폴더 + 텍스처에 적힌 상대 경로 (예: ..\..\Textures\Verso\xxx.png) */
            if ('\0' == szTexDrive[0])
            {
                strcpy_s(szFullPath, szDrive);
                strcat_s(szFullPath, szDir);
                strcat_s(szFullPath, szTexDir);
                strcat_s(szFullPath, szFileName);
                strcat_s(szFullPath, szEXT);
            }

            /* 2순위 : 파일이 없으면 FBX 폴더 + 파일 이름만 (기존 방식) */
            if ('\0' == szFullPath[0] ||
                INVALID_FILE_ATTRIBUTES == GetFileAttributesA(szFullPath))
            {
                strcpy_s(szFullPath, szDrive);
                strcat_s(szFullPath, szDir);
                strcat_s(szFullPath, szFileName);
                strcat_s(szFullPath, szEXT);
            }

            wchar_t         szPerfectPath[MAX_PATH] = { TEXT("") };

            MultiByteToWideChar(CP_ACP, 0, szFullPath, strlen(szFullPath), szPerfectPath, MAX_PATH);

            HRESULT     hr = {};

            ComPtr<ID3D11ShaderResourceView>        pSRV = { nullptr };

            if (false == strcmp(szEXT, ".dds"))
                hr = CreateDDSTextureFromFile(m_pDevice.Get(), szPerfectPath, nullptr, &pSRV);

            else if (false == strcmp(szEXT, ".tga"))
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
    m_pContext->PSSetShaderResources(iSlot, 1, m_Materials[eMaterialType][iIndex].GetAddressOf());
    
    return S_OK;
}

shared_ptr<CMaterial> CMaterial::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const aiMaterial* pAIMaterial, const char_t* pModelFilePath)
{

    auto    pInstance = shared_ptr<CMaterial>(new CMaterial(pDevice, pContext));

    if (FAILED(pInstance->Initialize(pAIMaterial, pModelFilePath)))
    {
        MSG_BOX("Failed to Created : CMaterial");
        pInstance.reset();
    }

    return pInstance;
}
