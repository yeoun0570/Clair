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
    /* 1. 단축키로 모드 바꾸기 (ImGui가 키보드를 쓰는 중이면 무시) */
    if (GetForegroundWindow() == g_hWnd && false == ImGui::GetIO().WantCaptureKeyboard)
    {
        if (CGameInstance::Get().Key_Down(DIK_1))
            m_eEditMode = EDITMODE::PLACE;
        if (CGameInstance::Get().Key_Down(DIK_2))
            m_eEditMode = EDITMODE::SELECT;
    }

    /* 2. ImGui 창 만들기 (라디오 버튼으로도 모드를 바꿀 수 있다) */
    Build_ImGui();

    /* 3. 3D 화면을 '막 클릭'했는지 : 모든 모드가 같이 쓰는 공통 조건 */
    bool_t  isMouseOnImGui = ImGui::GetIO().WantCaptureMouse;                       /* ImGui 창 위 */
    bool_t  isCameraRotating = CGameInstance::Get().Mouse_Pressing(DIMK::RBUTTON);  /* 카메라 회전 중 */

    bool_t  isSceneClicked = GetForegroundWindow() == g_hWnd
        && false == isMouseOnImGui
        && false == isCameraRotating
        && true == CGameInstance::Get().Mouse_Down(DIMK::LBUTTON);

    /* 4. 모드별 처리 */
    if (true == isSceneClicked)
    {
        switch (m_eEditMode)
        {
        case EDITMODE::PLACE:
            Spawn_On_Terrain(TEXT("Prototype_GameObject_Maelle"));
            break;

        case EDITMODE::SELECT:
            /* 오브젝트 선택은 [4. 오브젝트 선택]에서 구현 */
            break;

        default:
            break;
        }
    }
}

HRESULT CLevel_Editor::Render()
{
    Render_ImGui();

    return S_OK;
}

void CLevel_Editor::Build_ImGui()
{
    /* ImGui 테스트 창 */
    ImGui::Begin("Editor");
    ImGui::Text("Hello ImGui!");
    ImGui::Text("FPS : %.1f", ImGui::GetIO().Framerate);

    /* 작업 모드 선택 (단축키 1, 2) */
    ImGui::SeparatorText("Mode");

    if (ImGui::RadioButton("Place (1)", EDITMODE::PLACE == m_eEditMode))
        m_eEditMode = EDITMODE::PLACE;

    ImGui::SameLine();

    if (ImGui::RadioButton("Select (2)", EDITMODE::SELECT == m_eEditMode))
        m_eEditMode = EDITMODE::SELECT;

    ImGui::End();
}

void CLevel_Editor::Render_ImGui()
{
    /* 1. 메인 창 안의 ImGui를 그린다. */
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

    /* 2. 실행 창 밖으로 나간 ImGui 창들을 그린다. */
    if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        /* 엔진은 메인 렌더 타깃을 초기화 때 한 번만 묶는데,
           ImGui가 바깥 창을 그리면서 렌더 타깃을 바꾸고 되돌려 놓지 않는다.
           그래서 그리기 전에 저장해 두고, 그린 뒤에 다시 묶어 준다. */
        ComPtr<ID3D11RenderTargetView>  pBackupRTV = { nullptr };
        ComPtr<ID3D11DepthStencilView>  pBackupDSV = { nullptr };
        m_pContext->OMGetRenderTargets(1, pBackupRTV.GetAddressOf(), pBackupDSV.GetAddressOf());

        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();

        m_pContext->OMSetRenderTargets(1, pBackupRTV.GetAddressOf(), pBackupDSV.Get());
    }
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