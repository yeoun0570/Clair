#include "EditorApp.h"

#include "GameInstance.h"
#include "Level_Editor.h"

#include "Loader.h"

CEditorApp::CEditorApp()
{
}

CEditorApp::~CEditorApp()
{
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

    if (FAILED(Start_Level()))
        return E_FAIL;

    return S_OK;
}

void CEditorApp::Update(f32_t fTimeDelta)
{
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