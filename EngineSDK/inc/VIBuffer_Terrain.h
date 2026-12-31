#pragma once

#include "VIBuffer.h"

NS_BEGIN(Engine)

class ENGINE_DLL CVIBuffer_Terrain final : public CVIBuffer
{
protected:
	CVIBuffer_Terrain(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CVIBuffer_Terrain() = default;
public:
	virtual HRESULT Initialize_Prototype(const wchar_t* pHeightMapFilePath);
	virtual HRESULT Initialize(void* pArg) override;

public:
	bool_t Picking(fmatrix_t WorldMatrix, float3_t* pPickedPos);
	bool_t Get_Height(fmatrix_t WorldMatrix, const float3_t& vWorldPos, f32_t* pHeight);

private:
	uint32_t		m_iNumVerticesX{}, m_iNumVerticesZ{};

	shared_ptr<float3_t[]>	m_pVertexPositions = {};	/* 피킹용 정점 위치 */
	shared_ptr<uint32_t[]>	m_pIndices = {};			/* 피킹용 인덱스 */

public:
	static shared_ptr<CVIBuffer_Terrain> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const wchar_t* pHeightMapFilePath);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END