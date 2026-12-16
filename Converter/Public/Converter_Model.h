#pragma once

#include "Converter_Public.h"

class CConverter_Model final : public CConverter_Public
{
public:
	CConverter_Model();
	~CConverter_Model() = default;

public:
	bool_t Convert_Model(const char* pFilePath, const char* pSavePath, MODEL eType, fmatrix_t PreTransformMatrix = XMMatrixIdentity(), const char* pRootRefFilePath = nullptr);

private:
#pragma region BONE
	void	Ready_Bones(const aiNode* pAINode, int32_t iParentIndex, vector<BONE_DATA>& Bones);
	int32_t Find_BoneIndex(const vector<BONE_DATA>& Bones, const char* pName);
	void	Write_Bones(HANDLE hFile, const vector<BONE_DATA>& Bones);
#pragma endregion

#pragma region MESH
	bool_t Write_Mesh_ForAnim(HANDLE hFile, const aiMesh* pAIMesh, const vector<BONE_DATA>& Bones);
	void   Write_Mesh_ForNonAnim(HANDLE hFile, const aiMesh* pAIMesh, fmatrix_t PreTransformMatrix);
#pragma endregion

#pragma region MATERIAL
	bool_t Write_Material(HANDLE hFile, const aiMaterial* pAIMaterial, const char_t* pModelFilePath, const nlohmann::json& JsonMaterial);
#pragma endregion

};