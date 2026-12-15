#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CChannel
{
private:
	CChannel();
public:
	~CChannel() = default;

public:
	HRESULT Initialize(HANDLE hFile);
	void Update_TransformationMatrix(const vector<shared_ptr<class CBone>>& Bones, int32_t iBoneIndex, uint32_t* pLeftKeyFrameIndex, f32_t fCurrentTrackPosition);

public:
	const char_t* Get_Name() const {
		return m_szName;
	}



private:
	char_t				m_szName[MAX_PATH] = { };
	uint32_t			m_iNumKeyFrames = {};
	vector<KEYFRAME>	m_KeyFrames;

public:
	static shared_ptr<CChannel> Create(HANDLE hFile);
};

NS_END