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
	HRESULT Initialize(shared_ptr<class CModel> pModel, const aiNodeAnim* pAIChannel);
	void Update_TransformationMatrix(const vector<shared_ptr<class CBone>>& Bones, uint32_t* pLeftKeyFrameIndex, f32_t fCurrentTrackPosition);

private:
	char_t				m_szName[MAX_PATH] = { };
	uint32_t			m_iNumKeyFrames = {};
	vector<KEYFRAME>	m_KeyFrames;
	//uint32_t			m_iLeftKeyFrameIndex = {};

	uint32_t			m_iBoneIndex = {};

public:
	static shared_ptr<CChannel> Create(shared_ptr<class CModel> pModel, const aiNodeAnim* pAIChannel);
};

NS_END