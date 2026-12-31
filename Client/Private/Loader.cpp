#include "Loader.h"
#include "GameInstance.h"


#include "Camera_Free.h"
#include "BackGround.h"

#include "Terrain.h"
#include "Sky.h"

#include "Monster.h"
#include "Verso.h"
#include "Verso_Body.h"
#include "Verso_Face.h"
#include "Verso_Hair.h"

#include "Maelle.h"
#include "Maelle_Body.h"
#include "Maelle_Face.h"
#include "Maelle_Hair.h"
#include "Maelle_Weapon.h"


CLoader::CLoader(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: m_pDevice { pDevice }
	, m_pContext { pContext }
{
}

CLoader::~CLoader()
{
    WaitForSingleObject(m_hThread, INFINITE);

    DeleteObject(m_hThread);

    CloseHandle(m_hThread);

    DeleteCriticalSection(&m_CriticalSection);
}

uint32_t APIENTRY ThreadMain(void* pArg)
{
    auto        pLoader = static_cast<CLoader*>(pArg);

    if(FAILED(pLoader->Loading()))
        return 1;

    return 0;
}

HRESULT CLoader::Initialize(LEVEL eNextLevelID)
{
	m_eNextLevelID = eNextLevelID;

    InitializeCriticalSection(&m_CriticalSection);

	/* 스레드를 생성한다. */
    m_hThread = (HANDLE)_beginthreadex(nullptr, 0, ThreadMain, this, 0, nullptr);
    if (0 == m_hThread)
        return E_FAIL;


	return S_OK;
}

HRESULT CLoader::Loading()
{
    EnterCriticalSection(&m_CriticalSection);

    CoInitializeEx(nullptr, 0);

    HRESULT     hr = {};

    switch (m_eNextLevelID)
    {
    case LEVEL::LOGO:
        hr = Loading_For_LogoLV();
        break;

    case LEVEL::GAMEPLAY:
        hr = Loading_For_GamePlayLV();
        break;
    }

    if (FAILED(hr))
        return E_FAIL;

    CoUninitialize();

    LeaveCriticalSection(&m_CriticalSection);

    return S_OK;
}

#ifdef _DEBUG

void CLoader::Print_Text()
{
    SetWindowText(g_hWnd, m_szLoadingText);
}

#endif

HRESULT CLoader::Loading_For_LogoLV()
{
    lstrcpy(m_szLoadingText, TEXT("텍스쳐를 로딩 중 입니다."));

    /* For.Prototype_Component_Texture_BackGround */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::LOGO), TEXT("Prototype_Component_Texture_BackGround"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("Bin/Resources/Textures/Default%d.dds"), 2))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("모델을 로딩 중 입니다."));
    

    lstrcpy(m_szLoadingText, TEXT("사운드를 로딩 중 입니다."));
  
    lstrcpy(m_szLoadingText, TEXT("원형을 로딩 중 입니다."));
    /* For.Prototype_GameObject_BackGround */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::LOGO), TEXT("Prototype_GameObject_BackGround"),
        CBackGround::Create(m_pDevice, m_pContext))))
        return E_FAIL;


    lstrcpy(m_szLoadingText, TEXT("로딩이 완료되었습니다."));

    m_isFinished = true;

    return S_OK;
}

HRESULT CLoader::Loading_For_GamePlayLV()
{
#pragma region TEXTURE
    lstrcpy(m_szLoadingText, TEXT("텍스쳐를 로딩 중 입니다."));
    /* For.Prototype_Component_Texture_Terrain */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Terrain"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("Bin/Resources/Textures/Terrain/Tile0.jpg"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Sky */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Sky"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("Bin/Resources/Textures/SkyBox/Sky_%d.dds"), 4))))
        return E_FAIL;

#pragma endregion

#pragma region MODEL
    lstrcpy(m_szLoadingText, TEXT("모델을 로딩 중 입니다."));
    /* For.Prototype_Component_VIBuffer_Terrain */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VIBuffer_Terrain"),
        CVIBuffer_Terrain::Create(m_pDevice, m_pContext, TEXT("Bin/Resources/Textures/Terrain/Height.bmp")))))
        return E_FAIL;

    /* For.Prototype_Component_Model_Fiona */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Fiona"),
        CModel::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Tests/Fiona.model"))))
        return E_FAIL;

    /* For.Prototype_Component_Model_ForkLift */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_ForkLift"),
        CModel::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Tests/ForkLift.model"))))
        return E_FAIL;

    /* For.Prototype_Component_VIBuffer_Cube */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VIBuffer_Cube"),
        CVIBuffer_Cube::Create(m_pDevice, m_pContext))))
        return E_FAIL;


    ///* For.Prototype_Component_Model_Verso_Skeleton */
    //if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Verso_Skeleton"),
    //    CModel::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Verso/Skeleton.model"))))
    //    return E_FAIL;

    /* For.Prototype_Component_Model_Verso_Body_Default */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Verso_Body_Default"),
        CModel::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Verso/Outfits/Default.model"))))
        return E_FAIL;

    /* For.Prototype_Component_Model_Verso_Face_Default */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Verso_Face_Default"),
        CModel::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Verso/Faces/Default.model"))))
        return E_FAIL;

    /* For.Prototype_Component_Model_Verso_Hair_Default */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Verso_Hair_Default"),
        CModel::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Verso/Hair/Default.model"))))
        return E_FAIL;



    /* For.Prototype_Component_Model_Maelle_Skeleton */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Maelle_Skeleton"),
        CModel::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Maelle/Skeleton.model"))))
        return E_FAIL;

    /* For.Prototype_Component_Model_Maelle_Body_Default */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Maelle_Body_Default"),
        CModel::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Maelle/Outfits/Default.model"))))
        return E_FAIL;

    /* For.Prototype_Component_Model_Maelle_Body_Bikini */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Maelle_Body_Bikini"),
        CModel::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Maelle/Outfits/bikini.model"))))
        return E_FAIL;

    /* For.Prototype_Component_Model_Maelle_Face_Default */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Maelle_Face_Default"),
        CModel::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Maelle/Faces/Default.model"))))
        return E_FAIL;

    /* For.Prototype_Component_Model_Maelle_Hair_Default */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Maelle_Hair_Default"),
        CModel::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Maelle/Hair/Default.model"))))
        return E_FAIL;

    /* For.Prototype_Component_Model_Maelle_Hair_Clea */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Maelle_Hair_Clea"),
        CModel::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Maelle/Hair/clea.model"))))
        return E_FAIL;
#pragma endregion

#pragma region ANIMAITION
    lstrcpy(m_szLoadingText, TEXT("애니메이션을 로딩 중 입니다."));

    /* For.Prototype_Component_Animation_Verso_Idle */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Animation_Verso_Idle"),
        CAnimation::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Verso/Animations/Verso_Idle_Base.anim"))))
        return E_FAIL;


    /* For.Prototype_Component_Animation_Maelle_Idle */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Animation_Maelle_Idle"),
        CAnimation::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Maelle/Animations/Maelle_Idle_Base.anim"))))
        return E_FAIL;

    /* For.Prototype_Component_Animation_Maelle_Sprint_V2 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Animation_Maelle_Sprint_V2"),
        CAnimation::Create(m_pDevice, m_pContext, "Bin/Resources/Data/Characters/Maelle/Animations/Maelle_Sprint_V2.anim"))))
        return E_FAIL;
#pragma endregion

#pragma region SHADER

    lstrcpy(m_szLoadingText, TEXT("셰이더을 로딩 중 입니다."));
    /* For.Prototype_Component_VertexShader_Terrain */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VertexShader_Terrain"),
        CVertexShader::Create(m_pDevice, m_pContext, TEXT("Bin/ShaderFiles/VertexShader/VS_PosNorTex.hlsl"), VTXNORTEX::Elements, VTXNORTEX::iNumElements, "main_terrain"))))
        return E_FAIL;

    /* For.Prototype_Component_VertexShader_Mesh */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VertexShader_Mesh"),
        CVertexShader::Create(m_pDevice, m_pContext, TEXT("Bin/ShaderFiles/VertexShader/VS_Mesh.hlsl"), VTXMESH::Elements, VTXMESH::iNumElements))))
        return E_FAIL;

    /* For.Prototype_Component_VertexShader_AnimMesh */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VertexShader_AnimMesh"),
        CVertexShader::Create(m_pDevice, m_pContext, TEXT("Bin/ShaderFiles/VertexShader/VS_AnimMesh.hlsl"), VTXANIMMESH::Elements, VTXANIMMESH::iNumElements))))
        return E_FAIL;

    /* For.Prototype_Component_PixelShader_Terrain */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_PixelShader_Terrain"),
        CPixelShader::Create(m_pDevice, m_pContext, TEXT("Bin/ShaderFiles/PixelShader/PS_PosNorTex.hlsl"), "main_terrain"))))
        return E_FAIL;

    /* For.Prototype_Component_PixelShader_Mesh */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_PixelShader_Mesh"),
        CPixelShader::Create(m_pDevice, m_pContext, TEXT("Bin/ShaderFiles/PixelShader/PS_Mesh.hlsl")))))
        return E_FAIL;

    /* For.Prototype_Component_VertexShader_Cube */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VertexShader_Cube"),
        CVertexShader::Create(m_pDevice, m_pContext, TEXT("Bin/ShaderFiles/VertexShader/VS_Cube.hlsl"), VTXCUBE::Elements, VTXCUBE::iNumElements))))
        return E_FAIL;

    /* For.Prototype_Component_PixelShader_Cube */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_PixelShader_Cube"),
        CPixelShader::Create(m_pDevice, m_pContext, TEXT("Bin/ShaderFiles/PixelShader/PS_Cube.hlsl")))))
        return E_FAIL;

#pragma endregion

#pragma region SOUND

    lstrcpy(m_szLoadingText, TEXT("사운드를 로딩 중 입니다."));

#pragma endregion

#pragma region PROTOTYPE
    lstrcpy(m_szLoadingText, TEXT("원형을 로딩 중 입니다."));
    /* For.Prototype_GameObject_Terrain */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Terrain"),
        CTerrain::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Sky */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Sky"),
        CSky::Create(m_pDevice, m_pContext))))
        return E_FAIL;




    /* For.Prototype_GameObject_Camera_Free */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Camera_Free"),
        CCamera_Free::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Monster */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Monster"),
        CMonster::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Verso */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Verso"),
        CVerso::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Verso_Body */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Verso_Body"),
        CVerso_Body::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Verso_Face */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Verso_Face"),
        CVerso_Face::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Verso_Hair */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Verso_Hair"),
        CVerso_Hair::Create(m_pDevice, m_pContext))))
        return E_FAIL;





    /* For.Prototype_GameObject_Maelle */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Maelle"),
        CMaelle::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Maelle_Body */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Maelle_Body"),
        CMaelle_Body::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Maelle_Face */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Maelle_Face"),
        CMaelle_Face::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Maelle_Hair */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Maelle_Hair"),
        CMaelle_Hair::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Maelle_Hair */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Maelle_Weapon"),
        CMaelle_Weapon::Create(m_pDevice, m_pContext))))
        return E_FAIL;
#pragma endregion



    lstrcpy(m_szLoadingText, TEXT("로딩이 완료되었습니다."));

    m_isFinished = true;

    return S_OK;
}

shared_ptr<CLoader> CLoader::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, LEVEL eNextLevelID)
{
    auto    pInstance = shared_ptr<CLoader>(new CLoader(pDevice, pContext));

    if (FAILED(pInstance->Initialize(eNextLevelID)))
    {
        MSG_BOX("Failed to Created : CLoader");
        pInstance.reset();
    }

    return pInstance;
}
