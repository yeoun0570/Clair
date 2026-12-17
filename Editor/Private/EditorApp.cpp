#include "EditorApp.h"

#include "GameInstance.h"
#include "Level_Editor.h"

#include "Loader.h"

CEditorApp::CEditorApp()
{
}

CEditorApp::~CEditorApp()
{
    /* 엔진이 Device를 정리하기 전에, 만든 반대 순서로 ImGui 해제 */
    if (m_isImGuiReady)
    {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
    }

    CGameInstance::Get().Release_Engine();
}

HRESULT CEditorApp::Initialize()
{
    ENGINE_DESC     EngineDesc
    {
        .hInstance = g_hInstance,
        .hWnd = g_hWnd,
        .eWinMode = WINMODE::WIN,
        .iWinSizeX = g_iWinSizeX,
        .iWinSizeY = g_iWinSizeY,
        .iNumLevels = ETOUI(LEVEL::END),
    };

    if (FAILED(CGameInstance::Get().Initialize_Engine(EngineDesc, m_pDevice, m_pContext)))
        return E_FAIL;

    if (FAILED(Ready_Prototypes()))
        return E_FAIL;

    if (FAILED(Ready_ImGui()))
        return E_FAIL;

    if (FAILED(Start_Level()))
        return E_FAIL;

    return S_OK;
}

void CEditorApp::Update(f32_t fTimeDelta)
{
    /* ImGui 새 프레임 시작 : 반드시 ImGui 창을 만드는 코드(레벨 Update)보다 먼저 */
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    CGameInstance::Get().Update_Engine(fTimeDelta);
}

HRESULT CEditorApp::Render()
{
    float4_t        vClearColor = float4_t(0.3f, 0.3f, 0.3f, 1.f);   /* Client(파랑)와 구분되게 회색 */

    if (FAILED(CGameInstance::Get().Draw(&vClearColor)))
        return E_FAIL;

    return S_OK;
}

HRESULT CEditorApp::Start_Level()
{
    /* 공유하는 Client 오브젝트들이 LEVEL::GAMEPLAY 칸의 원형을 쓰기 때문에 같은 칸을 사용 */
    if (FAILED(CGameInstance::Get().Change_Level(ETOUI(LEVEL::GAMEPLAY),
        CLevel_Editor::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    return S_OK;
}

HRESULT CEditorApp::Ready_Prototypes()
{
    /* Client의 로더를 그대로 사용한다. */
    auto    pLoader = CLoader::Create(m_pDevice, m_pContext, LEVEL::GAMEPLAY);
    if (nullptr == pLoader)
        return E_FAIL;

    /* CLoader의 소멸자가 로딩 스레드가 끝날 때까지 기다린다. */
    pLoader.reset();

    return S_OK;
}

HRESULT CEditorApp::Ready_ImGui()
{
    /* 1. ImGui 컨텍스트 생성 */
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;   /* 키보드로 UI 이동 허용 */
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;       /* 창 붙이기(도킹) */
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;     /* 창을 실행 창 밖으로 빼기 */


    /* 2. 기본 색상 테마 */
    ImGui::StyleColorsDark();

    /* 창이 밖으로 나가면 진짜 윈도우 창이 되므로, 모서리 둥글기를 없애고 배경을 불투명하게 */
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 0.f;
        style.Colors[ImGuiCol_WindowBg].w = 1.f;
    }

    /* 3. 백엔드 연결 : 입력은 이 창에서, 그리기는 이 장치로 */
    if (false == ImGui_ImplWin32_Init(g_hWnd))
        return E_FAIL;

    if (false == ImGui_ImplDX11_Init(m_pDevice.Get(), m_pContext.Get()))
        return E_FAIL;

    m_isImGuiReady = true;


    return S_OK;
}

unique_ptr<CEditorApp> CEditorApp::Create()
{
    auto    pInstance = unique_ptr<CEditorApp>(new CEditorApp());

    if (FAILED(pInstance->Initialize()))
    {
        MSG_BOX("Failed to Created : CEditorApp");
        pInstance.reset();
    }

    return pInstance;
}