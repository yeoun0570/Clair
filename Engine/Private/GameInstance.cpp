#include "GameInstance.h"

#include "Level_Manager.h"
#include "Pipeline.h"

#include "Input_Device.h"

CGameInstance::CGameInstance()
{
}

HRESULT CGameInstance::Initialize_Engine(const ENGINE_DESC& EngineDesc, _Out_ ComPtr<ID3D11Device>& pDevice, _Out_ ComPtr<ID3D11DeviceContext>& pContext)
{
    m_vViewportSize = float2_t(EngineDesc.iWinSizeX, EngineDesc.iWinSizeY);

    m_pGraphic_Device = CGraphic_Device::Create(EngineDesc.hWnd, EngineDesc.eWinMode, EngineDesc.iWinSizeX, EngineDesc.iWinSizeY, pDevice, pContext);
    if (nullptr == m_pGraphic_Device)
        return E_FAIL;

    m_pInput_Device = CInput_Device::Create(EngineDesc.hInstance, EngineDesc.hWnd);
    if (nullptr == m_pInput_Device)
        return E_FAIL;

    m_pTimer_Manager = CTimer_Manager::Create();
    if (nullptr == m_pTimer_Manager)
        return E_FAIL;

    m_pLevel_Manager = CLevel_Manager::Create();
    if (nullptr == m_pLevel_Manager)
        return E_FAIL;

    m_pPrototype_Manager = CPrototype_Manager::Create(EngineDesc.iNumLevels);
    if (nullptr == m_pPrototype_Manager)
        return E_FAIL;

    m_pObject_Manager = CObject_Manager::Create(EngineDesc.iNumLevels);
    if (nullptr == m_pObject_Manager)
        return E_FAIL;

    m_pRenderer = CRenderer::Create(pDevice, pContext);
    if (nullptr == m_pRenderer)
        return E_FAIL;

    m_pPipeline = CPipeline::Create(pDevice, pContext);
    if (nullptr == m_pPipeline)
        return E_FAIL;

    m_pSampler_Manager = CSampler_Manager::Create(pDevice, pContext);
    if (nullptr == m_pSampler_Manager)
        return E_FAIL;

    m_pLight_Manager = CLight_Manager::Create(pDevice, pContext);
    if (nullptr == m_pLight_Manager)
        return E_FAIL;

    m_pPicking = CPicking::Create(EngineDesc.hWnd);
    if (nullptr == m_pPicking)
        return E_FAIL;

    m_pFont_Manager = CFont_Manager::Create(pDevice, pContext);
    if (nullptr == m_pFont_Manager)
        return E_FAIL;

    m_pRenderState = CRenderState::Create(pDevice, pContext);
    if (nullptr == m_pRenderState)
        return E_FAIL;

    return S_OK;
}

void CGameInstance::Update_Engine(f32_t fTimeDelta)
{
    m_pInput_Device->Update();

    m_pObject_Manager->Priority_Update(fTimeDelta);
    m_pObject_Manager->Update(fTimeDelta);

    m_pPipeline->Update();

    m_pPicking->Update();

    m_pObject_Manager->Late_Update(fTimeDelta);

    m_pLevel_Manager->Update(fTimeDelta);
}

HRESULT CGameInstance::Draw_Begin(const float4_t* pClearColor)
{
    if (FAILED(m_pGraphic_Device->Clear_BackBuffer_View(pClearColor)))
        return E_FAIL;
    if (FAILED(m_pGraphic_Device->Clear_DepthStencil_View()))
        return E_FAIL;

    if (FAILED(m_pPipeline->Bind_VertexShader(ETOUI(V_SLOT::FRAME))))
        return E_FAIL;
    if (FAILED(m_pPipeline->Bind_PixelShader(ETOUI(P_CB_SLOT::FRAME))))
        return E_FAIL;

    if (FAILED(m_pSampler_Manager->Bind_PixelShader(g_strLinearSamplerTag, ETOUI(P_SAMPLER_SLOT::LINEAR_SAMPLER))))
        return E_FAIL;
    if (FAILED(m_pSampler_Manager->Bind_PixelShader(g_strPointSamplerTag, ETOUI(P_SAMPLER_SLOT::POINT_SAMPLER))))
        return E_FAIL;




    return S_OK;
}

HRESULT CGameInstance::Draw(const float4_t* pClearColor)
{
    if (FAILED(Draw_Begin(pClearColor)))
        return E_FAIL;

    /* ±×¸°´Ù. */
    if (FAILED(m_pRenderer->Draw()))
        return E_FAIL;

    if (FAILED(m_pLevel_Manager->Render()))
        return E_FAIL;
    
    if (FAILED(Draw_End()))
        return E_FAIL;   

    return S_OK;
}

HRESULT CGameInstance::Draw_End()
{
    if (FAILED(m_pGraphic_Device->Present()))
        return E_FAIL;

    return S_OK;
}

HRESULT CGameInstance::Clear_Resources(uint32_t iClearLevelIndex)
{
    m_pObject_Manager->Clear(iClearLevelIndex);

    m_pPrototype_Manager->Clear(iClearLevelIndex);

    return S_OK;
}
f32_t CGameInstance::Random(f32_t fMin, f32_t fMax)
{
    return fMin + (static_cast<f32_t>(rand()) / RAND_MAX) * (fMax - fMin);
}
#pragma region TIMER_MANAGER
f32_t CGameInstance::Compute_TimeDelta(const wstring_t& strTimerTag)
{
    return m_pTimer_Manager->Compute_TimeDelta(strTimerTag);    
}

HRESULT CGameInstance::Add_Timer(const wstring_t& strTimerTag)
{
    return m_pTimer_Manager->Add_Timer(strTimerTag);
}

#pragma endregion

#pragma region LEVEL_MANAGER
HRESULT CGameInstance::Change_Level(uint32_t iLevelIndex, shared_ptr<class CLevel> pNewLevel)
{
    return m_pLevel_Manager->Change_Level(iLevelIndex, pNewLevel);;
}
#pragma endregion
#pragma region PROTOTYPE_MANAGER
HRESULT CGameInstance::Add_Prototype(uint32_t iPrototypeLevelIndex, const wstring_t& strPrototypeTag, shared_ptr<class CPrototype> pPrototype)
{
    return m_pPrototype_Manager->Add_Prototype(iPrototypeLevelIndex, strPrototypeTag, pPrototype);
}

shared_ptr<CPrototype> CGameInstance::Clone_Prototype(uint32_t iPrototypeLevelIndex, const wstring_t& strPrototypeTag, void* pArg)
{
    return m_pPrototype_Manager->Clone_Prototype(iPrototypeLevelIndex, strPrototypeTag, pArg);
}
#pragma endregion
#pragma region OBJECT_MANAGER
HRESULT CGameInstance::Add_GameObject(uint32_t iPrototypeLevelIndex, const wstring_t& strPrototypeTag, uint32_t iLayerLevelIndex, const wstring_t& strLayerTag, void* pArg, shared_ptr<class CGameObject>* ppOut)
{
    return m_pObject_Manager->Add_GameObject(iPrototypeLevelIndex, strPrototypeTag, iLayerLevelIndex, strLayerTag, pArg, ppOut);
}

#pragma endregion
#pragma region RENDERER
HRESULT CGameInstance::Add_RenderGroup(RENDERGROUP eGroup, shared_ptr<class CGameObject> pRenderObject)
{
    return m_pRenderer->Add_RenderGroup(eGroup, pRenderObject);
}
#pragma endregion
#pragma region PIPELINE
const float4x4_t* CGameInstance::Get_Transform(D3DTS eTransformState) const
{
    return m_pPipeline->Get_Transform(eTransformState);
}

const float4x4_t* CGameInstance::Get_Ortho_Transform(D3DTS eTransformState) const
{
    return m_pPipeline->Get_Ortho_Transform(eTransformState);
}

const float4x4_t* CGameInstance::Get_Transform_Inverse(D3DTS eTransformState) const
{
    return m_pPipeline->Get_Transform_Inverse(eTransformState);
}

const float4x4_t* CGameInstance::Get_Ortho_Transform_Inverse(D3DTS eTransformState) const
{
    return m_pPipeline->Get_Ortho_Transform_Inverse(eTransformState);
}

const float4_t* CGameInstance::Get_CamPosition() const
{
    return m_pPipeline->Get_CamPosition();
}

void CGameInstance::Set_Transform(D3DTS eTransformState, fmatrix_t TransformMatrix)
{
    m_pPipeline->Set_Transform(eTransformState, TransformMatrix);
}

void CGameInstance::Set_Ortho_Transform(D3DTS eTransformState, fmatrix_t TransformMatrix)
{
    m_pPipeline->Set_Ortho_Transform(eTransformState, TransformMatrix);
}
#pragma endregion

#pragma region SAMPLER_MANAGER

HRESULT CGameInstance::Add_SamplerState(const wstring_t& strSamplerTag, const D3D11_SAMPLER_DESC& SamplerDesc)
{
    return m_pSampler_Manager->Add_SamplerState(strSamplerTag, SamplerDesc);
}

HRESULT CGameInstance::Bind_PixelShader_Sampler(const wstring_t& strSamplerTag, uint32_t iSlot)
{
    return m_pSampler_Manager->Bind_PixelShader(strSamplerTag, iSlot);
}

int8_t CGameInstance::Get_DIKeyState(uint8_t byKeyID)
{
    return m_pInput_Device->Get_DIKeyState(byKeyID);
}

int8_t CGameInstance::Get_DIMouseState(DIMK eMouse)
{
    return m_pInput_Device->Get_DIMouseState(eMouse);
}

int32_t CGameInstance::Get_DIMouseMove(DIMM eMouseState)
{
    return m_pInput_Device->Get_DIMouseMove(eMouseState);
}

bool_t CGameInstance::Key_Down(uint8_t byKeyID)
{
    return m_pInput_Device->Key_Down(byKeyID);
}

bool_t CGameInstance::Key_Pressing(uint8_t byKeyID)
{
    return m_pInput_Device->Key_Pressing(byKeyID);
}

bool_t CGameInstance::Key_Up(uint8_t byKeyID)
{
    return m_pInput_Device->Key_Up(byKeyID);
}

bool_t CGameInstance::Mouse_Down(DIMK eMouse)
{
    return m_pInput_Device->Mouse_Down(eMouse);
}

bool_t CGameInstance::Mouse_Pressing(DIMK eMouse)
{
    return m_pInput_Device->Mouse_Pressing(eMouse);
}

bool_t CGameInstance::Mouse_Up(DIMK eMouse)
{
    return m_pInput_Device->Mouse_Up(eMouse);
}
#pragma endregion
#pragma endregion

#pragma region LIGHT_MANAGER
HRESULT CGameInstance::Add_Light(LIGHT eType, const LIGHT_DESC& LightDesc)
{
    return m_pLight_Manager->Add_Light(eType, LightDesc);
}

HRESULT CGameInstance::Bind_Light_VertexShader(uint32_t iIndex, uint32_t iSlot)
{
    return m_pLight_Manager->Bind_VertexShader(iIndex, iSlot);
}

HRESULT CGameInstance::Bind_Light_PixelShader(uint32_t iIndex, uint32_t iSlot)
{
    return m_pLight_Manager->Bind_PixelShader(iIndex, iSlot);
}


#pragma endregion

#pragma region PICKING
void CGameInstance::Transform_Picking_ToLocalSpace(fmatrix_t WorldMatrixInverse, _Out_ vector_t& vRayPos, _Out_ vector_t& vRayDir) const
{
    m_pPicking->Transform_ToLocalSpace(WorldMatrixInverse, vRayPos, vRayDir);
}
#pragma endregion

#pragma region FONT_MANAGER
HRESULT CGameInstance::Add_Font(const wstring_t& strFontTag, const wchar_t* pFontFilePath)
{
    m_pFont_Manager->Add_Font(strFontTag, pFontFilePath);

    return S_OK;
}
void CGameInstance::Render_Font(const wstring_t& strFontTag, const wchar_t* pText, fvector_t vPosition, fvector_t vColor, f32_t fRotation, fvector_t vOrigin, fvector_t vScale)
{
    m_pFont_Manager->Render(strFontTag, pText, vPosition, vColor, fRotation, vOrigin, vScale);
}
#pragma endregion

#pragma region RENDERSTATE
HRESULT CGameInstance::Bind_RenderState(RENDERSTATE eState, const wstring_t& strRenderStateTag)
{
    return m_pRenderState->Bind_RenderState(eState, strRenderStateTag);
}
#pragma endregion


void CGameInstance::Release_Engine()
{
    m_pRenderState.reset();

    m_pFont_Manager.reset();

    m_pInput_Device.reset();

    m_pPicking.reset();

    m_pLight_Manager.reset();

    m_pSampler_Manager.reset();

    m_pPipeline.reset();

    m_pRenderer.reset();

    m_pObject_Manager.reset();

    m_pPrototype_Manager.reset();

    m_pLevel_Manager.reset();
    
    m_pTimer_Manager.reset();

    m_pGraphic_Device.reset();
}
