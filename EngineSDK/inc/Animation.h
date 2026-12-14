#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CAnimation final
{
private:
	CAnimation();
public:
	~CAnimation() = default;

public:
	HRESULT Initialize(shared_ptr<class CModel> pModel, const aiAnimation* pAIAnimation);
	bool_t Update_TransformationMatrices(const vector<shared_ptr<class CBone>>& Bones, bool_t isLoop, f32_t fTimeDelta);
	void Reset();

private:
	char_t				m_szName[MAX_PATH] = { "" };
	f32_t				m_fDuration = {};
	f32_t				m_fTickPerSecond = {};
	f32_t				m_fCurrentTrackPosition = {};

	uint32_t			m_iNumChannels = {};
	vector<shared_ptr<class CChannel>>		m_Channels;
	vector<uint32_t>	m_iLeftKeyFrameIndices;



public:
	static shared_ptr<CAnimation> Create(shared_ptr<class CModel> pModel, const aiAnimation* pAIAnimation);
	shared_ptr<CAnimation> Clone();

};

NS_END