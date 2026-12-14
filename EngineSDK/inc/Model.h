#pragma once

#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CModel final : public CComponent
{
private:
	CModel(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	CModel(const CModel& Prototype);
public:
	virtual ~CModel() = default;

public:
	uint32_t Get_NumMeshes() const {
		return m_iNumMeshes;
	}

	int32_t Get_BoneIndex(const char_t* pBoneName);

public:
	void Set_Animation(uint32_t iAnimIdx, bool_t iLoop = true);

public:
	virtual HRESULT Initialize_Prototype(MODEL eType, const char_t* pModelFilePath, fmatrix_t PreTransformMatrix);
	virtual HRESULT Initialize(void* pArg) override;

	

public:
	bool_t Play_Animation(f32_t fTimeDelta);
	HRESULT Render(uint32_t iMeshIndex);
	HRESULT Bind_Material_PixelShader(uint32_t iMeshIndex, aiTextureType eMaterialType, uint32_t iSlot, uint32_t iTextureIndex = 0);
	HRESULT Bind_BoneMatrix_VertexShader(uint32_t iMeshIndex, uint32_t iSlot);
	

private:
	const aiScene*				m_pAIScene = { nullptr };
	Assimp::Importer			m_Importer = {};
	float4x4_t					m_PreTransformMatrix = {};
	MODEL						m_eType = {};

private:
	uint32_t							m_iNumMeshes = { };
	vector<shared_ptr<class CMesh>>		m_Meshes; 

	uint32_t							m_iNumMaterials = {};
	vector<shared_ptr<class CMaterial>>	m_Materials;

	vector<shared_ptr<class CBone>>		m_Bones;

	bool_t									m_isAnimLoop = { false };
	bool_t									m_isAnimFinished = { false };
	int32_t								m_iCurrentAnimIndex = {-1};
	uint32_t								m_iNumAnimations = {};	
	vector<shared_ptr<class CAnimation>>	m_Animations;



public:
	HRESULT Ready_Meshes(fmatrix_t PreTransformMatrix);
	HRESULT Ready_Materials(const char_t* pModelFilePath);
	HRESULT Ready_Bones(const aiNode* pAINode, int32_t iParentIndex = -1);
	HRESULT Ready_Animations();
public:
	static shared_ptr<CModel> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, MODEL eType, const char_t* pModelFilePath, fmatrix_t PreTransformMatrix);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};


NS_END