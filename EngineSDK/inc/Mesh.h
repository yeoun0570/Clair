#pragma once

#include "VIBuffer.h"

NS_BEGIN(Engine)

class ENGINE_DLL CMesh final : public CVIBuffer
{
protected:
	CMesh(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CMesh() = default;

public:
	uint32_t Get_MaterialIndex() const {
		return m_iMaterialIndex;
	}
public:
	virtual HRESULT Initialize_Prototype(MODEL eType, HANDLE hFile);
	virtual HRESULT Initialize(void* pArg) override;

	
public:
	HRESULT Bind_BoneMatrix_VertexShader(const vector<shared_ptr<class CBone>>& Bones, uint32_t iSlot);

private:
	uint32_t			m_iMaterialIndex = {  };
	uint32_t			m_iNumBones = {};
	vector<int32_t>		m_iBoneIndices;
	vector<float4x4_t>	m_OffsetMatrices;
	float4x4_t			m_BoneMatrices[512] = { };
	shared_ptr<class CConstantBuffer>		m_pCB = { nullptr };

public:
	static shared_ptr<CMesh> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, MODEL eType, HANDLE hFile);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END