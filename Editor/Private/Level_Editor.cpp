#include "Level_Editor.h"

#include "GameInstance.h"
#include "Camera_Free.h"

/* 종류 이름 : PLACETYPE 순서와 같아야 한다 */
static const char* szTypeNames[ETOUI(PLACETYPE::END)] = { "Character", "Monster", "NPC", "Enviroment" };


/* 맵 이름으로 쓸 수 있는지 : 영어, 숫자, _, - 만 허용 */
static bool_t Is_ValidMapName(const char_t* pName)
{
    if ('\0' == pName[0])
        return false;

    for (uint32_t i = 0; '\0' != pName[i]; ++i)
    {
        char_t      c = pName[i];

        bool_t      isValid = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
            || (c >= '0' && c <= '9') || '_' == c || '-' == c;

        if (false == isValid)
            return false;
    }

    return true;
}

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

    if (FAILED(Ready_Placeables()))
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

        if (CGameInstance::Get().Key_Down(DIK_DELETE))
            Delete_Selected();

        if (CGameInstance::Get().Key_Pressing(DIK_LCONTROL) && CGameInstance::Get().Key_Down(DIK_D))
            Duplicate_Selected();
    }

    /* 2. ImGui 창 만들기 (라디오 버튼으로도 모드를 바꿀 수 있다) */
    Build_ImGui();
    Build_PlacedList();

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
            Spawn_On_Terrain(m_Placeables[m_iSelectedPlaceable]);
            break;

        case EDITMODE::SELECT:
            Select_Object();
            break;

        default:
            break;
        }
    }

    /* 선택한 오브젝트를 마우스로 옮기고 돌린다 */
    Drag_Selected();

    if (EDITMODE::SELECT == m_eEditMode && GetForegroundWindow() == g_hWnd && false == isMouseOnImGui)
        Rotate_Selected_ByWheel();

    /* 5. 선택된 오브젝트 표시 */
    Draw_SelectedBox();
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

    Build_MapMenu();

    /* 작업 모드 선택 (단축키 1, 2) */
    ImGui::SeparatorText("Mode");

    if (ImGui::RadioButton("Place (1)", EDITMODE::PLACE == m_eEditMode))
        m_eEditMode = EDITMODE::PLACE;

    ImGui::SameLine();

    if (ImGui::RadioButton("Select (2)", EDITMODE::SELECT == m_eEditMode))
        m_eEditMode = EDITMODE::SELECT;

    /* 배치할 오브젝트 고르기 */
    ImGui::SeparatorText("Objects");

    for (uint32_t i = 0; i < ETOUI(PLACETYPE::END); ++i)
    {
        /* 접혀 있는 종류는 건너뛴다 */
        if (false == ImGui::CollapsingHeader(szTypeNames[i], ImGuiTreeNodeFlags_DefaultOpen))
            continue;

        for (uint32_t j = 0; j < m_Placeables.size(); ++j)
        {
            if (i != ETOUI(m_Placeables[j].eType))
                continue;

            /* 클릭한 순간에만 true, 두 번째 인자는 '고른 줄로 색칠할지' */
            if (ImGui::Selectable(m_Placeables[j].pName, j == m_iSelectedPlaceable))
                m_iSelectedPlaceable = j;
        }
    }

    /* 배치할 때 적용할 회전과 크기 */
    ImGui::SeparatorText("Placement");

    ImGui::DragFloat3("Rotation", &m_vPlaceRotation.x, 1.f, -180.f, 180.f, "%.1f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::DragFloat3("Scale", &m_vPlaceScale.x, 0.01f, 0.01f, 100.f, "%.2f", ImGuiSliderFlags_AlwaysClamp);

    if (ImGui::Button("Reset"))
    {
        m_vPlaceRotation = float3_t(0.f, 0.f, 0.f);
        m_vPlaceScale = float3_t(1.f, 1.f, 1.f);
    }

    /* 선택된 오브젝트 */
    ImGui::SeparatorText("Selected");

    if (-1 == m_iSelectedPlaced)
    {
        ImGui::Text("None");
    }
    else
    {
        PLACED_DESC& Placed = m_PlacedObjects[m_iSelectedPlaced];

        ImGui::InputText("Name", Placed.szName, MAX_PATH);

        /* 위의 Placement에도 Rotation, Scale이 있으므로 ID를 구분한다 */
        ImGui::PushID("Selected");

        /* 위치 : 현재 값을 꺼내 보여 주고, 바뀌었을 때만 다시 넣는다 */
        float3_t    vPosition = {};
        XMStoreFloat3(&vPosition, Placed.pTransformCom->Get_State(STATE::POSITION));

        bool_t      isMoved = ImGui::DragFloat3("Position", &vPosition.x, 0.1f);

        /* 체크를 바꾼 순간에도 한 번 적용한다 */
        if (ImGui::Checkbox("Snap to terrain", &m_isSnapToTerrain))
            isMoved = true;

        if (true == isMoved)
        {
            /* 지형 밖이면 false를 돌려주고 높이는 그대로 둔다 */
            if (true == m_isSnapToTerrain)
                m_pTerrainBufferCom->Get_Height(XMLoadFloat4x4(m_pTerrainTransformCom->Get_WorldMatrixPtr()), vPosition, &vPosition.y);

            Placed.pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&vPosition), 1.f));
        }

        /* 회전 */
        if (ImGui::DragFloat3("Rotation", &Placed.vRotation.x, 1.f, -180.f, 180.f, "%.1f", ImGuiSliderFlags_AlwaysClamp))
            Placed.pTransformCom->Rotation(Placed.vRotation.x, Placed.vRotation.y, Placed.vRotation.z);

        /* 크기 */
        float3_t    vScale = Placed.pTransformCom->Get_Scale();

        if (ImGui::DragFloat3("Scale", &vScale.x, 0.01f, 0.01f, 100.f, "%.2f", ImGuiSliderFlags_AlwaysClamp))
            Placed.pTransformCom->SetUp_Scale(vScale.x, vScale.y, vScale.z);

        ImGui::PopID();

        /* 삭제, 복사 : 목록이 바뀌면 위의 Placed를 더 쓸 수 없으므로 반드시 맨 마지막에 둔다 */
        bool_t      isDuplicate = ImGui::Button("Duplicate");
        ImGui::SameLine();
        bool_t      isDelete = ImGui::Button("Delete");

        if (true == isDuplicate)
            Duplicate_Selected();
        else if (true == isDelete)
            Delete_Selected();
    }

    ImGui::End();
}

void CLevel_Editor::Build_MapMenu()
{
    ImGui::SeparatorText("Map");

    ImGui::Text("Current : %s", '\0' == m_szCurrentMap[0] ? "(New Map)" : m_szCurrentMap);

    /* 이름 입력 */
    ImGui::InputText("Map Name", m_szMapName, ARRAYSIZE(m_szMapName));

    /* 목록에서 고르면 위의 입력 칸에 이름이 들어간다 */
    if (ImGui::BeginCombo("Map List", "Select..."))
    {
        /* 목록을 펼친 순간에만 폴더를 다시 확인한다 */
        if (ImGui::IsWindowAppearing())
            Refresh_MapList();

        for (auto& strName : m_MapNames)
        {
            if (ImGui::Selectable(strName.c_str(), strName == m_szMapName))
                strcpy_s(m_szMapName, strName.c_str());
        }

        ImGui::EndCombo();
    }

    /* 저장 */
    if (ImGui::Button("Save"))
    {
        bool_t      isExist = INVALID_FILE_ATTRIBUTES != GetFileAttributes(Get_MapPath().c_str());

        if (false == Is_ValidMapName(m_szMapName))
            MSG_BOX("Map Name : use only A-Z, 0-9, _, -");
        else if (true == isExist && 0 != strcmp(m_szMapName, m_szCurrentMap))
            ImGui::OpenPopup("Overwrite?");
        else
            Save_NamedMap();
    }

    ImGui::SameLine();

    /* 불러오기 */
    if (ImGui::Button("Load"))
    {
        if (false == Is_ValidMapName(m_szMapName))
            MSG_BOX("Map Name : use only A-Z, 0-9, _, -");
        else
            Load_NamedMap();
    }

    /* 덮어쓰기 확인 창 */
    if (ImGui::BeginPopupModal("Overwrite?", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::Text("%s.map already exists. Overwrite?", m_szMapName);

        if (ImGui::Button("Yes"))
        {
            Save_NamedMap();
            ImGui::CloseCurrentPopup();
        }

        ImGui::SameLine();

        if (ImGui::Button("No"))
            ImGui::CloseCurrentPopup();

        ImGui::EndPopup();
    }
}

void CLevel_Editor::Build_PlacedList()
{
    ImGui::Begin("Placed Objects");
    ImGui::Text("Count : %d", static_cast<int>(m_PlacedObjects.size()));

    /* 전체 삭제 : 실수로 누를 수 있으므로 한 번 더 물어본다 */
    if (ImGui::Button("Clear All"))
        ImGui::OpenPopup("Clear All?");

    if (ImGui::BeginPopupModal("Clear All?", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::Text("Delete all placed objects?");

        if (ImGui::Button("Yes"))
        {
            Clear_Placed();
            ImGui::CloseCurrentPopup();
        }

        ImGui::SameLine();

        if (ImGui::Button("No"))
            ImGui::CloseCurrentPopup();

        ImGui::EndPopup();
    }

    for (uint32_t i = 0; i < ETOUI(PLACETYPE::END); ++i)
    {
        if (false == ImGui::CollapsingHeader(szTypeNames[i], ImGuiTreeNodeFlags_DefaultOpen))
            continue;

        for (uint32_t j = 0; j < m_PlacedObjects.size(); ++j)
        {
            if (i != ETOUI(m_PlacedObjects[j].Desc.eType))
                continue;

            /* 이름은 서로 같아질 수 있으므로 고유 번호로 구분한다 */
            ImGui::PushID(static_cast<int>(m_PlacedObjects[j].iID));

            /* 클릭하면 3D 화면에서 클릭한 것과 똑같이 번호만 바꾼다 */
            if (ImGui::Selectable(m_PlacedObjects[j].szName, static_cast<int32_t>(j) == m_iSelectedPlaced))
                m_iSelectedPlaced = static_cast<int32_t>(j);

            ImGui::PopID();
        }
    }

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

HRESULT CLevel_Editor::Ready_Placeables()
{
    /* 종류, 표시 이름, 원형 태그, 레이어 태그 */

#pragma region CHARACTERS
    m_Placeables.push_back(PLACEABLE_DESC{ PLACETYPE::CHARACTER, "Maelle",
        TEXT("Prototype_GameObject_Maelle"), TEXT("Layer_Characters"),
        BoundingBox(float3_t(0.f, 0.78f, 0.f), float3_t(0.45f, 0.8f, 0.3f)) });

#pragma endregion

#pragma region ENVIROMENT

#pragma endregion

#pragma region NPC

#pragma endregion

#pragma region TEST
    m_Placeables.push_back(PLACEABLE_DESC{ PLACETYPE::MONSTER, "Fiona", // 테스트용
        TEXT("Prototype_GameObject_Monster"), TEXT("Layer_Monster"),
        BoundingBox(float3_t(0.f, 0.7f, 0.f), float3_t(0.4f, 0.75f, 0.4f)) });
#pragma endregion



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


HRESULT CLevel_Editor::Spawn_On_Terrain(const PLACEABLE_DESC& Desc)
{
    /* 1. 마우스 광선이 지형에 맞았는지 */
    float3_t    vPickedPos = {};

    if (false == m_pTerrainBufferCom->Picking(XMLoadFloat4x4(m_pTerrainTransformCom->Get_WorldMatrixPtr()), &vPickedPos))
        return E_FAIL;

    /* 2. 맞은 위치에 생성 */
    return Spawn_Object(Desc, vPickedPos, m_vPlaceRotation, m_vPlaceScale);
}

HRESULT CLevel_Editor::Spawn_Object(const PLACEABLE_DESC& Desc, const float3_t& vPosition, const float3_t& vRotation, const float3_t& vScale)
{
    /* 1. 오브젝트 생성 (어떤 원형이든 같은 방식) */
    shared_ptr<CGameObject>     pGameObject = { nullptr };

    if (FAILED(CGameInstance::Get().Add_GameObject(ETOUI(LEVEL::GAMEPLAY), Desc.strPrototypeTag,
        ETOUI(LEVEL::GAMEPLAY), Desc.strLayerTag, nullptr, &pGameObject)))
        return E_FAIL;

    auto    pTransformCom = dynamic_pointer_cast<CTransform>(pGameObject->Find_Component(g_strTransformComTag));
    if (nullptr == pTransformCom)
        return E_FAIL;

    /* 2. 위치, 크기, 회전 적용 */
    pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&vPosition), 1.f));
    pTransformCom->SetUp_Scale(vScale.x, vScale.y, vScale.z);
    pTransformCom->Rotation(vRotation.x, vRotation.y, vRotation.z);

    /* 3. 나중에 선택할 수 있도록 기억 */
    PLACED_DESC     Placed{ Desc, pGameObject, pTransformCom, vRotation, m_iNextID++ };
    sprintf_s(Placed.szName, "%s_%u", Desc.pName, Placed.iID);

    m_PlacedObjects.push_back(Placed);

    return S_OK;
}

void CLevel_Editor::Select_Object()
{
    /* 아무것도 안 맞으면 선택 해제 상태로 남는다 */
    m_iSelectedPlaced = -1;

    /* 단위 행렬을 넘기면 월드 공간의 광선을 그대로 받는다 */
    vector_t    vRayPos, vRayDir;
    CGameInstance::Get().Transform_Picking_ToLocalSpace(XMMatrixIdentity(), vRayPos, vRayDir);

    f32_t       fMinDist = FLT_MAX;

    for (uint32_t i = 0; i < m_PlacedObjects.size(); ++i)
    {
        /* 상자를 오브젝트의 위치, 회전, 크기에 맞춘다 */
        /* BoundingOrientedBox : 회전하는 상자 (OBB) */
        BoundingOrientedBox     Box;
        BoundingOrientedBox::CreateFromBoundingBox(Box, m_PlacedObjects[i].Desc.Box);
        Box.Transform(Box, XMLoadFloat4x4(m_PlacedObjects[i].pTransformCom->Get_WorldMatrixPtr()));

        f32_t   fDist = {};
        if (Box.Intersects(vRayPos, vRayDir, fDist) && fDist < fMinDist)
        {
            fMinDist = fDist;
            m_iSelectedPlaced = static_cast<int32_t>(i);
        }
    }

    /* 맞은 것이 있으면 바로 끌 수 있게 준비한다 */
    if (-1 != m_iSelectedPlaced)
    {
        vector_t    vHitPos = vRayPos + vRayDir * fMinDist;

        m_fDragHeight = XMVectorGetY(vHitPos);
        XMStoreFloat3(&m_vDragOffset, m_PlacedObjects[m_iSelectedPlaced].pTransformCom->Get_State(STATE::POSITION) - vHitPos);
        m_isDragging = true;
    }
}

void CLevel_Editor::Draw_SelectedBox()
{
    if (-1 == m_iSelectedPlaced)
        return;

    /* 1. 선택할 때와 똑같은 상자를 만들고, 꼭짓점 8개를 꺼낸다 */
    const PLACED_DESC& Placed = m_PlacedObjects[m_iSelectedPlaced];

    BoundingOrientedBox     Box;
    BoundingOrientedBox::CreateFromBoundingBox(Box, Placed.Desc.Box);
    Box.Transform(Box, XMLoadFloat4x4(Placed.pTransformCom->Get_WorldMatrixPtr()));

    float3_t    vCorners[8] = {};
    Box.GetCorners(vCorners);

    /* 2. 월드 좌표 -> 화면 좌표 */
    matrix_t    ViewProj = XMLoadFloat4x4(CGameInstance::Get().Get_Transform(D3DTS::VIEW))
        * XMLoadFloat4x4(CGameInstance::Get().Get_Transform(D3DTS::PROJ));

    ImGuiViewport* pViewport = ImGui::GetMainViewport();
    ImVec2          vPoints[8] = {};

    for (uint32_t i = 0; i < 8; ++i)
    {
        float4_t    vClip = {};
        XMStoreFloat4(&vClip, XMVector4Transform(XMVectorSetW(XMLoadFloat3(&vCorners[i]), 1.f), ViewProj));

        /* 카메라 뒤에 있는 점은 화면 좌표를 구할 수 없으므로 그리지 않는다 */
        if (vClip.w <= 0.f)
            return;

        /* w로 나누면 -1 ~ 1, 이것을 창 크기에 맞춘다 (y는 위아래가 반대) */
        vPoints[i].x = pViewport->Pos.x + (vClip.x / vClip.w + 1.f) * 0.5f * pViewport->Size.x;
        vPoints[i].y = pViewport->Pos.y + (1.f - vClip.y / vClip.w) * 0.5f * pViewport->Size.y;
    }

    /* 3. 선 12개로 잇는다 (3D 화면보다는 앞, ImGui 창보다는 뒤) */
    ImDrawList* pDrawList = ImGui::GetBackgroundDrawList(pViewport);
    const ImU32     iColor = IM_COL32(255, 220, 0, 255);

    for (uint32_t i = 0; i < 4; ++i)
    {
        uint32_t    iNext = (i + 1) % 4;

        pDrawList->AddLine(vPoints[i], vPoints[iNext], iColor, 2.f);            /* 앞면 */
        pDrawList->AddLine(vPoints[i + 4], vPoints[iNext + 4], iColor, 2.f);    /* 뒷면 */
        pDrawList->AddLine(vPoints[i], vPoints[i + 4], iColor, 2.f);            /* 앞뒤 연결 */
    }
}


void CLevel_Editor::Drag_Selected()
{
    if (false == m_isDragging)
        return;

    /* 버튼을 뗐거나 선택이 사라졌으면 끝 */
    if (-1 == m_iSelectedPlaced || false == CGameInstance::Get().Mouse_Pressing(DIMK::LBUTTON))
    {
        m_isDragging = false;
        return;
    }

    /* 클릭만 했을 때 움직이지 않도록, 마우스가 조금 움직인 뒤부터 시작한다 */
    if (false == ImGui::IsMouseDragging(ImGuiMouseButton_Left))
        return;

    /* 1. 마우스 광선이 수평면과 만나는 거리 */
    vector_t    vRayPos, vRayDir;
    CGameInstance::Get().Transform_Picking_ToLocalSpace(XMMatrixIdentity(), vRayPos, vRayDir);

    f32_t       fDirY = XMVectorGetY(vRayDir);

    /* 광선이 평면과 거의 나란하면 만나지 않는다 (0으로 나누기 방지) */
    if (fabsf(fDirY) < 0.001f)
        return;

    f32_t       fDist = (m_fDragHeight - XMVectorGetY(vRayPos)) / fDirY;

    /* 카메라 뒤쪽이거나 너무 멀면 무시한다 */
    if (fDist <= 0.f || fDist > 1000.f)
        return;

    /* 2. 만난 지점 + 처음 잡았을 때의 차이 = 새 위치 */
    float3_t    vPosition = {};
    XMStoreFloat3(&vPosition, vRayPos + vRayDir * fDist + XMLoadFloat3(&m_vDragOffset));

    /* 3. 지형에 붙이기 (지형 밖이면 옮기지 않는다) */
    if (true == m_isSnapToTerrain)
    {
        if (false == m_pTerrainBufferCom->Get_Height(XMLoadFloat4x4(m_pTerrainTransformCom->Get_WorldMatrixPtr()), vPosition, &vPosition.y))
            return;
    }

    m_PlacedObjects[m_iSelectedPlaced].pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&vPosition), 1.f));
}

void CLevel_Editor::Rotate_Selected_ByWheel()
{
    if (-1 == m_iSelectedPlaced)
        return;

    int32_t     iWheel = CGameInstance::Get().Get_DIMouseMove(DIMM::WHEEL);

    if (0 == iWheel)
        return;

    PLACED_DESC& Placed = m_PlacedObjects[m_iSelectedPlaced];

    /* 휠 한 칸은 보통 120 -> 한 칸에 15도 */
    Placed.vRotation.y += iWheel / 120.f * 15.f;

    /* ImGui 칸의 범위(-180 ~ 180)에 맞춘다 */
    if (Placed.vRotation.y > 180.f)
        Placed.vRotation.y -= 360.f;
    else if (Placed.vRotation.y < -180.f)
        Placed.vRotation.y += 360.f;

    Placed.pTransformCom->Rotation(Placed.vRotation.x, Placed.vRotation.y, Placed.vRotation.z);
}

void CLevel_Editor::Delete_Selected()
{
    if (-1 == m_iSelectedPlaced)
        return;

    /* 엔진 쪽 : 다음 프레임에 레이어에서 빠진다 */
    m_PlacedObjects[m_iSelectedPlaced].pGameObject->Set_Dead();

    /* 에디터 쪽 : 목록에서 빼고 선택을 해제한다 */
    m_PlacedObjects.erase(m_PlacedObjects.begin() + m_iSelectedPlaced);
    m_iSelectedPlaced = -1;
}

HRESULT CLevel_Editor::Duplicate_Selected()
{
    if (-1 == m_iSelectedPlaced)
        return E_FAIL;

    /* 목록에 새로 추가하면 참조가 깨질 수 있으므로 복사해 둔다 */
    PLACED_DESC     Source = m_PlacedObjects[m_iSelectedPlaced];

    /* 겹치지 않게 옆으로 1만큼 옮긴다 */
    float3_t        vPosition = {};
    XMStoreFloat3(&vPosition, Source.pTransformCom->Get_State(STATE::POSITION));
    vPosition.x += 1.f;

    if (true == m_isSnapToTerrain)
        m_pTerrainBufferCom->Get_Height(XMLoadFloat4x4(m_pTerrainTransformCom->Get_WorldMatrixPtr()), vPosition, &vPosition.y);

    if (FAILED(Spawn_Object(Source.Desc, vPosition, Source.vRotation, Source.pTransformCom->Get_Scale())))
        return E_FAIL;

    /* 새로 만든 것(맨 뒤)을 선택한다 */
    m_iSelectedPlaced = static_cast<int32_t>(m_PlacedObjects.size()) - 1;

    return S_OK;
}

void CLevel_Editor::Clear_Placed()
{
    for (auto& Placed : m_PlacedObjects)
        Placed.pGameObject->Set_Dead();

    m_PlacedObjects.clear();
    m_iSelectedPlaced = -1;
    m_iNextID = 0;
    m_szCurrentMap[0] = '\0';   /* 다 지우면 새 맵으로 본다 */
}

HRESULT CLevel_Editor::Save_Map(const wchar_t* pFilePath)
{
    /* 1. 배치된 것들을 저장용 구조체로 옮긴다 */
    vector<MAP_OBJECT_DESC>     Objects;

    for (auto& Placed : m_PlacedObjects)
    {
        MAP_OBJECT_DESC     Object{};

        wcscpy_s(Object.szPrototypeTag, Placed.Desc.strPrototypeTag.c_str());
        wcscpy_s(Object.szLayerTag, Placed.Desc.strLayerTag.c_str());
        strcpy_s(Object.szName, Placed.szName);

        XMStoreFloat3(&Object.vPosition, Placed.pTransformCom->Get_State(STATE::POSITION));
        Object.vRotation = Placed.vRotation;
        Object.vScale = Placed.pTransformCom->Get_Scale();

        Objects.push_back(Object);
    }

    MAP_HEADER      Header{ { 'C', 'M', 'A', 'P' }, 1, static_cast<uint32_t>(Objects.size()) };

    /* 2. 파일을 연다 (이미 있으면 덮어쓴다) */
    HANDLE  hFile = CreateFile(pFilePath, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (INVALID_HANDLE_VALUE == hFile)
        return E_FAIL;

    /* 3. 머리말, 오브젝트 배열 순서로 쓴다 */
    DWORD       dwByte = {};
    DWORD       dwSize = static_cast<DWORD>(sizeof(MAP_OBJECT_DESC) * Objects.size());

    bool_t      isSaved = WriteFile(hFile, &Header, sizeof(MAP_HEADER), &dwByte, nullptr)
        && WriteFile(hFile, Objects.data(), dwSize, &dwByte, nullptr);

    CloseHandle(hFile);

    return true == isSaved ? S_OK : E_FAIL;
}


HRESULT CLevel_Editor::Load_Map(const wchar_t* pFilePath)
{
    /* 1. 파일을 읽는다 (Client와 같은 함수) */
    vector<MAP_OBJECT_DESC>     Objects;

    if (FAILED(Read_MapFile(pFilePath, Objects)))
        return E_FAIL;

    /* 2. 에디터 목록에 없는 오브젝트가 있으면 중단한다 */
    for (auto& Object : Objects)
    {
        if (-1 == Find_Placeable(Object.szPrototypeTag))
            return E_FAIL;
    }

    /* 3. 문제가 없으니 이제 기존 배치를 지운다 */
    Clear_Placed();

    /* 4. 저장된 값으로 다시 만든다 */
    for (auto& Object : Objects)
    {
        PLACEABLE_DESC      Desc = m_Placeables[Find_Placeable(Object.szPrototypeTag)];
        Desc.strLayerTag = Object.szLayerTag;

        if (FAILED(Spawn_Object(Desc, Object.vPosition, Object.vRotation, Object.vScale)))
            return E_FAIL;

        /* 자동으로 붙은 이름을 저장된 이름으로 바꾼다 */
        strcpy_s(m_PlacedObjects.back().szName, Object.szName);
    }

    return S_OK;
}

int32_t CLevel_Editor::Find_Placeable(const wchar_t* pPrototypeTag)
{
    for (uint32_t i = 0; i < m_Placeables.size(); ++i)
    {
        if (m_Placeables[i].strPrototypeTag == pPrototypeTag)
            return static_cast<int32_t>(i);
    }

    return -1;
}


wstring_t CLevel_Editor::Get_MapPath()
{
    /* %hs : char 문자열을 wchar_t 문자열 안에 넣을 때 쓴다 */
    wchar_t     szPath[MAX_PATH] = {};
    swprintf_s(szPath, TEXT("Bin/Resources/Data/Maps/%hs.map"), m_szMapName);

    return szPath;
}

void CLevel_Editor::Refresh_MapList()
{
    m_MapNames.clear();

    /* 폴더에서 .map 파일을 하나씩 찾는다 */
    WIN32_FIND_DATAA    FindData = {};
    HANDLE              hFind = FindFirstFileA("Bin/Resources/Data/Maps/*.map", &FindData);

    if (INVALID_HANDLE_VALUE == hFind)
        return;

    do
    {
        /* 뒤의 ".map" 4글자를 뗀다 */
        string      strName = FindData.cFileName;
        strName = strName.substr(0, strName.length() - 4);

        /* 입력 칸에 넣을 수 있는 이름만 목록에 올린다 */
        if (strName.length() < ARRAYSIZE(m_szMapName) && true == Is_ValidMapName(strName.c_str()))
            m_MapNames.push_back(strName);

    } while (FindNextFileA(hFind, &FindData));

    FindClose(hFind);
}

void CLevel_Editor::Save_NamedMap()
{
    /* 폴더가 없으면 만든다 (이미 있으면 아무 일도 없다) */
    CreateDirectory(TEXT("Bin/Resources/Data/Maps"), nullptr);

    if (FAILED(Save_Map(Get_MapPath().c_str())))
    {
        MSG_BOX("Failed to Save : Map");
        return;
    }

    strcpy_s(m_szCurrentMap, m_szMapName);
    MSG_BOX("Map Saved");
}

void CLevel_Editor::Load_NamedMap()
{
    if (FAILED(Load_Map(Get_MapPath().c_str())))
    {
        MSG_BOX("Failed to Load : Map");
        return;
    }

    strcpy_s(m_szCurrentMap, m_szMapName);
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