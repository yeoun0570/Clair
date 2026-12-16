#include "Picking.h"

#include "GameInstance.h"

CPicking::CPicking(HWND hWnd)
    : m_hWnd{ hWnd }
{
}

HRESULT CPicking::Initialize()
{
    return S_OK;
}

void CPicking::Update()
{
    /* 1. 창 기준 마우스 좌표 */
    POINT ptMouse{};
    GetCursorPos(&ptMouse);
    ScreenToClient(m_hWnd, &ptMouse);

    /* 2. 창 좌표 -> 투영 공간(-1 ~ 1) */
    float2_t vViewportSize = CGameInstance::Get().ViewportSize();

    vector_t vMouse = XMVectorSet(
        ptMouse.x / (vViewportSize.x * 0.5f) - 1.f,
        ptMouse.y / -(vViewportSize.y * 0.5f) + 1.f,
        0.f,
        1.f);

    /* 3. 투영 공간 -> 뷰 공간 */
    matrix_t ProjInverse = XMLoadFloat4x4(CGameInstance::Get().Get_Transform_Inverse(D3DTS::PROJ));
    vMouse = XMVector3TransformCoord(vMouse, ProjInverse);

    vector_t vRayPos = XMVectorSet(0.f, 0.f, 0.f, 1.f);	/* 뷰 공간에서 카메라는 원점 */
    vector_t vRayDir = vMouse - vRayPos;

    /* 4. 뷰 공간 -> 월드 공간 */
    matrix_t ViewInverse = XMLoadFloat4x4(CGameInstance::Get().Get_Transform_Inverse(D3DTS::VIEW));
    vRayPos = XMVector3TransformCoord(vRayPos, ViewInverse);
    vRayDir = XMVector3Normalize(XMVector3TransformNormal(vRayDir, ViewInverse));

    XMStoreFloat4(&m_vRayPos, vRayPos);
    XMStoreFloat4(&m_vRayDir, vRayDir);
}

void CPicking::Transform_ToLocalSpace(fmatrix_t WorldMatrixInverse, vector_t& vRayPos, vector_t& vRayDir) const
{
    /* 월드의 역행렬을 월드 공간까지 내려와 있는 m_vRayPos 카메라 원점 위치에 곱하면
        카메라 원점 행렬 * 월드 역행렬 -> 카메라 원점의 로컬 스페이스*/
    vRayPos = XMVector3TransformCoord(XMLoadFloat4(&m_vRayPos), WorldMatrixInverse);

    /* 마찬가지로 월드 행렬까지 내려온 카메라로부터 마우스 방향인 m_vRayDir에다가 월드 역행렬을 곱하면 로컬 스페이스*/
    vRayDir = XMVector3Normalize(XMVector3TransformNormal(XMLoadFloat4(&m_vRayDir), WorldMatrixInverse));
}

unique_ptr<CPicking> CPicking::Create(HWND hWnd)
{
    auto    pInstance = unique_ptr<CPicking>(new CPicking(hWnd));

    if (FAILED(pInstance->Initialize()))
    {
        MSG_BOX("Failed to Created : CPicking");
        pInstance.reset();
    }

    return pInstance;
}