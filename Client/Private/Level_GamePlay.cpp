#include "Level_GamePlay.h"

#include "GameInstance.h"

#include "Camera_Free.h"

CLevel_GamePlay::CLevel_GamePlay(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CLevel { pDevice, pContext }
{
}

HRESULT CLevel_GamePlay::Initialize()
{
    if (FAILED(Ready_Lights()))
        return E_FAIL;

    if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
        return E_FAIL;

    if (FAILED(Ready_Layer_Characters(TEXT("Layer_Characters"))))
        return E_FAIL;

    if (FAILED(Ready_Layer_Monster(TEXT("Layer_Monster"))))
        return E_FAIL;

    if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround"))))
        return E_FAIL;

    if (FAILED(Ready_Map(TEXT("Bin/Resources/Data/Maps/Test2.map"))))
        return E_FAIL;

	return S_OK;
}

void CLevel_GamePlay::Update(f32_t fTimeDelta)
{
}

HRESULT CLevel_GamePlay::Render()
{
#ifdef _DEBUG
    SetWindowText(g_hWnd, TEXT("게임플레이레벨입니다."));
#endif
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Lights()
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

HRESULT CLevel_GamePlay::Ready_Layer_Camera(const wstring_t& strLayerTag)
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

HRESULT CLevel_GamePlay::Ready_Layer_Characters(const wstring_t& strLayerTag)
{
    //if (FAILED(CGameInstance::Get().Add_GameObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Verso"),
    //    ETOUI(LEVEL::GAMEPLAY), strLayerTag)))
    //    return E_FAIL;

    if (FAILED(CGameInstance::Get().Add_GameObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Maelle"),
        ETOUI(LEVEL::GAMEPLAY), strLayerTag)))
        return E_FAIL;


    return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Monster(const wstring_t& strLayerTag)
{
    //for (uint32_t i = 0; i < 10; ++i)
    //{
        if (FAILED(CGameInstance::Get().Add_GameObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Monster"),
            ETOUI(LEVEL::GAMEPLAY), strLayerTag)))
            return E_FAIL;
    //}
    

    return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_BackGround(const wstring_t& strLayerTag)
{
    if (FAILED(CGameInstance::Get().Add_GameObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Terrain"),
        ETOUI(LEVEL::GAMEPLAY), strLayerTag)))
        return E_FAIL;

    if (FAILED(CGameInstance::Get().Add_GameObject(ETOUI(LEVEL::GAMEPLAY),
        TEXT("Prototype_GameObject_Sky"),
        ETOUI(LEVEL::GAMEPLAY), strLayerTag)))
        return E_FAIL;


    return S_OK;
}


HRESULT CLevel_GamePlay::Ready_Map(const wchar_t* pFilePath)
{
    vector<MAP_OBJECT_DESC>     Objects;

    if (FAILED(Read_MapFile(pFilePath, Objects)))
    {
        MSG_BOX("Failed to Load : Map");
        return E_FAIL;
    }

    for (auto& Object : Objects)
    {
        /* 1. 저장된 태그로 오브젝트를 만든다 */
        shared_ptr<CGameObject>     pGameObject = { nullptr };

        if (FAILED(CGameInstance::Get().Add_GameObject(ETOUI(LEVEL::GAMEPLAY), Object.szPrototypeTag,
            ETOUI(LEVEL::GAMEPLAY), Object.szLayerTag, nullptr, &pGameObject)))
            return E_FAIL;

        auto    pTransformCom = dynamic_pointer_cast<CTransform>(pGameObject->Find_Component(g_strTransformComTag));
        if (nullptr == pTransformCom)
            return E_FAIL;

        /* 2. 위치, 크기, 회전 적용 (에디터의 Spawn_Object와 같은 순서) */
        pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&Object.vPosition), 1.f));
        pTransformCom->SetUp_Scale(Object.vScale.x, Object.vScale.y, Object.vScale.z);
        pTransformCom->Rotation(Object.vRotation.x, Object.vRotation.y, Object.vRotation.z);
    }

    return S_OK;
}

shared_ptr<CLevel_GamePlay> CLevel_GamePlay::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto    pInstance = shared_ptr<CLevel_GamePlay>(new CLevel_GamePlay(pDevice, pContext));

    if (FAILED(pInstance->Initialize()))
    {
        MSG_BOX("Failed to Created : CLevel_GamePlay");
        pInstance.reset();
    }

    return pInstance;
}
