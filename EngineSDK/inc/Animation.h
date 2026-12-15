#pragma once

#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CAnimation final : public CComponent
{
private:
	CAnimation(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	CAnimation(const CAnimation& Prototype);
public:
	~CAnimation() = default;

public:
	HRESULT Initialize_Prototype(const char_t* pAnimFilePath);
	virtual HRESULT Initialize(void* pArg) override;
	bool_t Update_TransformationMatrices(const vector<shared_ptr<class CBone>>& Bones, bool_t isLoop, f32_t fTimeDelta);
	HRESULT Bind_Bones(const vector<shared_ptr<class CBone>>& Bones);
	void Reset();

private:
	char_t				m_szName[MAX_PATH] = { "" };
	f32_t				m_fDuration = {};
	f32_t				m_fTickPerSecond = {};
	f32_t				m_fCurrentTrackPosition = {};

	uint32_t			m_iNumChannels = {};
	vector<shared_ptr<class CChannel>>		m_Channels;
	vector<uint32_t>	m_iLeftKeyFrameIndices;

	vector<int32_t>		m_BoneIndices;		/* 채널 i 가 움직일 뼈 번호 (모델에 없으면 -1) */



public:
	static shared_ptr<CAnimation> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pAnimFilePath);
	virtual shared_ptr<CPrototype> Clone(void* pArg);

};

NS_END