#include "Level_Editor.h"

#include "GameInstance.h"
#include "Camera_Free.h"

CLevel_Editor::CLevel_Editor(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CLevel{ pDevice, pContext }
{
}

HRESULT CLevel_Editor::Initialize()
{
    if (FAILED(Ready_Lights()))
        return E_FAIL;

    if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
        return E_FAIL;

    if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround"))))
        return E_FAIL;

    return S_OK;
}

void CLevel_Editor::Update(f32_t fTimeDelta)
{
    bool_t  isLButtonDown = (CGameInstance::Get().Get_DIMouseState(DIMK::LBUTTON) & 0x80) != 0;

    /* 에디터 창이 활성 상태일 때, 안 눌림 -> 눌림 순간에만 */
    if (GetForegroundWindow() == g_hWnd && true == isLButtonDown && false == m_isPrevLButtonDown)
        Spawn_On_Terrain(TEXT("Prototype_GameObject_Maelle"));

    m_isPrevLButtonDown = isLButtonDown;
}

HRESULT CLevel_Editor::Render()
{
    return S_OK;
}

HRESULT CLevel_Editor::Ready_Lights()
{
    LIGHT_DESC      LightDesc{
        .vDirection = float4_t(1.f, -1.f, 1.f, 0.f),
        .vDiffuse = float4_t(1.f, 1.f, 1.f, 1.f),
        .vAmbient = float4_t(0.4f, 0.4f, 0.4f, 1.f),
        .vSpecular = float4_t(1.f, 1.f, 1.f, 1.f),
    };

    if (FAILED(CGameInstance::Get().Add_Light(LIGHT::DIRECTIONAL, LightDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT CLevel_Editor::Ready_Layer_Camera(const wstring_t& strLayerTag)
{
    CCamera_Free::CAMERA_FREE_DESC       CameraFreeDesc{};
    CameraFreeDesc.vEye = float3_t(0.f, 20.f, -10.f);
    CameraFreeDesc.vAt = float3_t(0.f, 0.f, 0.f);
    CameraFreeDesc.fFovy = 65.f;
    CameraFreeDesc.fNear = 0.1f;
    CameraFreeDesc.fFar = 1000.f;
    CameraFreeDesc.fMouseSensor = 0.05f;
    CameraFreeDesc.fSpeedPerSec = 20.f;
    CameraFreeDesc.fRotationDegreePerSec = 180.f;

    if (FAILED(CGameInstance::Get().Add_GameObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Camera_Free"),
        ETOUI(LEVEL::GAMEPLAY), strLayerTag, &CameraFreeDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT CLevel_Editor::Ready_Layer_BackGround(const wstring_t& strLayerTag)
{
    shared_ptr<CGameObject>     pTerrain = { nullptr };

    if (FAILED(CGameInstance::Get().Add_GameObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Terrain"),
        ETOUI(LEVEL::GAMEPLAY), strLayerTag, nullptr, &pTerrain)))
        return E_FAIL;

    /* 피킹에 필요한 지형의 버퍼와 월드 행렬을 보관해 둔다. */
    m_pTerrainBufferCom = dynamic_pointer_cast<CVIBuffer_Terrain>(pTerrain->Find_Component(TEXT("Com_VIBuffer")));
    m_pTerrainTransformCom = dynamic_pointer_cast<CTransform>(pTerrain->Find_Component(g_strTransformComTag));

    if (nullptr == m_pTerrainBufferCom || nullptr == m_pTerrainTransformCom)
        return E_FAIL;

    return S_OK;
}


HRESULT CLevel_Editor::Spawn_On_Terrain(const wstring_t& strPrototypeTag)
{
    /* 1. 마우스 광선이 지형에 맞았는지 */
    float3_t    vPickedPos = {};

    if (false == m_pTerrainBufferCom->Picking(XMLoadFloat4x4(m_pTerrainTransformCom->Get_WorldMatrixPtr()), &vPickedPos))
        return E_FAIL;

    /* 2. 오브젝트 생성 (어떤 원형이든 같은 방식) */
    shared_ptr<CGameObject>     pGameObject = { nullptr };

    if (FAILED(CGameInstance::Get().Add_GameObject(ETOUI(LEVEL::GAMEPLAY), strPrototypeTag,
        ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Placed"), nullptr, &pGameObject)))
        return E_FAIL;

    /* 3. 맞은 위치로 이동 */
    auto    pTransformCom = dynamic_pointer_cast<CTransform>(pGameObject->Find_Component(g_strTransformComTag));
    if (nullptr == pTransformCom)
        return E_FAIL;

    pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&vPickedPos), 1.f));

    return S_OK;
}

shared_ptr<CLevel_Editor> CLevel_Editor::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto    pInstance = shared_ptr<CLevel_Editor>(new CLevel_Editor(pDevice, pContext));

    if (FAILED(pInstance->Initialize()))
    {
        MSG_BOX("Failed to Created : CLevel_Editor");
        pInstance.reset();
    }

    return pInstance;
}