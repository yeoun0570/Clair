#pragma once

/* aiNode, aiBone, aiNodeAnim */


/* 애니메이션에 따른 상태값을 표현하기위한 뼈대의 정보. */
/* 상태값 = 독립적이다(x) 부모와의 연계를 통해서 구성(o)*/


#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CBone final 
{
private:
	CBone();
public:
	~CBone() = default;

public:
	bool_t Compare_Name(const char_t* pName) {
		return !strcmp(pName, m_szName);
	}

	matrix_t Get_CombinedTransformationMatrix() const {
		return XMLoadFloat4x4(&m_CombinedTransformationMatrix);
	}

	const float4x4_t* Get_CombinedTransformationMatrixPtr() const {
		return &m_CombinedTransformationMatrix;
	}

	void Set_TransformationMatrix(fmatrix_t TransformationMatrix);

public:
	//HRESULT Initialize(const aiNode* pAINode, int32_t iParentBoneIndex);
	HRESULT Initialize(HANDLE hFile);
	void Update_CombinedTransformationMatrix(const vector<shared_ptr<class CBone>>& Bones);

public:
	matrix_t Get_TransformationMatrix() const {
		return XMLoadFloat4x4(&m_TransformationMatrix);
	}

	const char_t* Get_Name() const {
		return m_szName;
	}

	bool_t Is_Root() const {
		return -1 == m_iParentBoneIndex;
	}
	
private:
	char_t				m_szName[MAX_PATH] = { };
	float4x4_t			m_TransformationMatrix = {}; /* 내 뼈만의 상태행렬 */
	float4x4_t			m_CombinedTransformationMatrix = {}; /* 내뼈행렬 * 부모뼈행렬 */

	int32_t				m_iParentBoneIndex = { -1 };


public:
	//static shared_ptr<CBone> Create(const aiNode* pAINode, int32_t iParentBoneIndex);
	static shared_ptr<CBone> Create(HANDLE hFile);
	shared_ptr<CBone> Clone();
};

NS_END