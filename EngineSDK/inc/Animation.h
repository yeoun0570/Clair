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
	void Update_TransformationMatrices(const vector<shared_ptr<class CBone>>& Bones, f32_t fTimeDelta);

private:
	char_t				m_szName[MAX_PATH] = { "" };
	f32_t				m_fDuration = {};
	f32_t				m_fTickPerSecond = {};
	f32_t				m_fCurrentTrackPosition = {};

	uint32_t			m_iNumChannels = {};
	vector<shared_ptr<class CChannel>>		m_Channels;



public:
	static shared_ptr<CAnimation> Create(shared_ptr<class CModel> pModel, const aiAnimation* pAIAnimation);
};

NS_END