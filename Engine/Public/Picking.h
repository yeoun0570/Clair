#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CPicking final
{
private:
	CPicking(HWND hWnd);
public:
	~CPicking() = default;

public:
	const float4_t* Get_RayPos() const {
		return &m_vRayPos;
	}
	const float4_t* Get_RayDir() const {
		return &m_vRayDir;
	}

public:
	HRESULT Initialize();
	void Update();

public:
	void Transform_ToLocalSpace(fmatrix_t WorldMatrixInverse, vector_t& vRayPos, vector_t& vRayDir) const;

private:
	HWND			m_hWnd = {};
	float4_t		m_vRayPos = {};		/* 월드 공간 광선 시작점 */
	float4_t		m_vRayDir = {};		/* 월드 공간 광선 방향 */

public:
	static unique_ptr<CPicking> Create(HWND hWnd);
};

NS_END