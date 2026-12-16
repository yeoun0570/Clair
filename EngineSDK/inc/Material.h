#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CMaterial final 
{
private:
	CMaterial(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	~CMaterial() = default;

public:
	HRESULT Initialize(HANDLE hFile);
	HRESULT Bind_PixelShader(aiTextureType eMaterialType, uint32_t iIndex, uint32_t iSlot);
	HRESULT Bind_JsonTexture_PixelShader(uint32_t iJsonIndex, uint32_t iSlot);

private:
	ComPtr<ID3D11Device>			m_pDevice = { nullptr };
	ComPtr<ID3D11DeviceContext>		m_pContext = { nullptr };


	vector<ComPtr<ID3D11ShaderResourceView>>		m_Materials[AI_TEXTURE_TYPE_MAX];	

	MATERIAL_DESC									m_MaterialDesc = {};
	vector<string>									m_JsonTexturePaths;		/* json 텍스처 경로 (칸 번호 = json textures 번호). */
	vector<ComPtr<ID3D11ShaderResourceView>>		m_JsonTextures;			/* 처음 Bind 할 때 불러와서 보관 (칸 번호 = 경로 칸 번호) */
	shared_ptr<class CConstantBuffer>				m_pCB = { nullptr };

private:
	HRESULT Load_Texture(const char_t* pFullPath, ComPtr<ID3D11ShaderResourceView>& pOutSRV);

public:
	static shared_ptr<CMaterial> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, HANDLE hFile);



};

NS_END