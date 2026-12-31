#include "VIBuffer_Terrain.h"

#include "GameInstance.h"

CVIBuffer_Terrain::CVIBuffer_Terrain(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CVIBuffer { pDevice, pContext }
{
}

HRESULT CVIBuffer_Terrain::Initialize_Prototype(const wchar_t* pHeightMapFilePath)
{
    BITMAPFILEHEADER            fh = {};
    BITMAPINFOHEADER            ih = {};
    shared_ptr<uint32_t[]>      pPixel = {};

    DWORD       dwByte = {};
    HANDLE      hFile = CreateFile(pHeightMapFilePath, GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (0 == hFile)
        return E_FAIL;

    ReadFile(hFile, &fh, sizeof fh, &dwByte, nullptr);
    ReadFile(hFile, &ih, sizeof ih, &dwByte, nullptr);

    m_iNumVerticesX = ih.biWidth;
    m_iNumVerticesZ = ih.biHeight;

    m_iNumVertices = m_iNumVerticesX * m_iNumVerticesZ;

    pPixel = make_shared<uint32_t[]>(m_iNumVertices);

    ReadFile(hFile, pPixel.get(), sizeof uint32_t * m_iNumVertices, &dwByte, nullptr);

#pragma region PUBLIC
    m_iNumVertexBuffers = 1;
    m_iVertexStride = sizeof VTXNORTEX;   
    m_iIndexStride = 4;
    m_iNumIndices = (m_iNumVerticesX - 1) * (m_iNumVerticesZ - 1) * 2 * 3;
    m_eIndexFormat = DXGI_FORMAT_R32_UINT;
    m_ePrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
         
#pragma endregion

#pragma region VERTEXBUFFER
    D3D11_BUFFER_DESC       VertexBufferDesc{};
    VertexBufferDesc.ByteWidth = m_iVertexStride * m_iNumVertices;
    VertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    VertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    VertexBufferDesc.CPUAccessFlags = 0;
    VertexBufferDesc.MiscFlags = 0;
    VertexBufferDesc.StructureByteStride = m_iVertexStride;
    m_pVertexPositions = make_shared<float3_t[]>(m_iNumVertices);

    shared_ptr<VTXNORTEX[]> pVertices = make_shared<VTXNORTEX[]>(m_iNumVertices);

    for (uint32_t i = 0; i < m_iNumVerticesZ; i++)
    {
        for (uint32_t j = 0; j < m_iNumVerticesX; j++)
        {
            uint32_t    iIndex = i * m_iNumVerticesX + j;


            /*
            pPixel[iIndex] : 11111111 11011111 11011111 11011111
        &                    00000000 00000000 00000000 11111111
                             00000000 00000000 00000000 11011111
                             */

            pVertices[iIndex].vPosition = float3_t(j, (pPixel[iIndex] & 0x000000ff) / 10.f, i);
            m_pVertexPositions[iIndex] = pVertices[iIndex].vPosition;
            pVertices[iIndex].vNormal = float3_t(0.f, 0.f, 0.f);
            pVertices[iIndex].vTexcoord = float2_t(j / (m_iNumVerticesX - 1.f), i / (m_iNumVerticesZ - 1.f));
        }
    }


#pragma endregion

#pragma region INDEXBUFFER
    D3D11_BUFFER_DESC       IndexBufferDesc{};
    IndexBufferDesc.ByteWidth = m_iIndexStride * m_iNumIndices;
    IndexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    IndexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    IndexBufferDesc.CPUAccessFlags = 0;
    IndexBufferDesc.MiscFlags = 0;
    IndexBufferDesc.StructureByteStride = m_iIndexStride;

    shared_ptr<uint32_t[]> pIndices = make_shared<uint32_t[]>(m_iNumIndices);

    uint32_t        iNumIndices = {};

    for (uint32_t i = 0; i < m_iNumVerticesZ - 1; i++)
    {
        for (uint32_t j = 0; j < m_iNumVerticesX - 1; j++)
        {
            uint32_t    iIndex = i * m_iNumVerticesX + j;

            uint32_t    iIndices[4] = {
                iIndex + m_iNumVerticesX, 
                iIndex + m_iNumVerticesX + 1,
                iIndex + 1,
                iIndex
            };

            vector_t    vSour, vDest, vNormal;

            pIndices[iNumIndices++] = iIndices[0];
            pIndices[iNumIndices++] = iIndices[1];
            pIndices[iNumIndices++] = iIndices[2];

            vSour = XMLoadFloat3(&pVertices[iIndices[1]].vPosition) - XMLoadFloat3(&pVertices[iIndices[0]].vPosition);
            vDest = XMLoadFloat3(&pVertices[iIndices[2]].vPosition) - XMLoadFloat3(&pVertices[iIndices[1]].vPosition);
            vNormal = XMVector3Normalize(XMVector3Cross(vSour, vDest));

            XMStoreFloat3(&pVertices[iIndices[0]].vNormal,
                XMLoadFloat3(&pVertices[iIndices[0]].vNormal) + vNormal);
            XMStoreFloat3(&pVertices[iIndices[1]].vNormal,
                XMLoadFloat3(&pVertices[iIndices[1]].vNormal) + vNormal);
            XMStoreFloat3(&pVertices[iIndices[2]].vNormal,
                XMLoadFloat3(&pVertices[iIndices[2]].vNormal) + vNormal);



            pIndices[iNumIndices++] = iIndices[0];
            pIndices[iNumIndices++] = iIndices[2];
            pIndices[iNumIndices++] = iIndices[3];

            vSour = XMLoadFloat3(&pVertices[iIndices[2]].vPosition) - XMLoadFloat3(&pVertices[iIndices[0]].vPosition);
            vDest = XMLoadFloat3(&pVertices[iIndices[3]].vPosition) - XMLoadFloat3(&pVertices[iIndices[2]].vPosition);
            vNormal = XMVector3Normalize(XMVector3Cross(vSour, vDest));

            XMStoreFloat3(&pVertices[iIndices[0]].vNormal,
                XMLoadFloat3(&pVertices[iIndices[0]].vNormal) + vNormal);
            XMStoreFloat3(&pVertices[iIndices[2]].vNormal,
                XMLoadFloat3(&pVertices[iIndices[2]].vNormal) + vNormal);
            XMStoreFloat3(&pVertices[iIndices[3]].vNormal,
                XMLoadFloat3(&pVertices[iIndices[3]].vNormal) + vNormal);
        }
    }

    for (uint32_t i = 0; i < m_iNumVertices; i++)
    {
        XMStoreFloat3(&pVertices[i].vNormal,
            XMVector3Normalize(XMLoadFloat3(&pVertices[i].vNormal)));
    }


    D3D11_SUBRESOURCE_DATA          VertexInitialData{
        .pSysMem = pVertices.get(),
    };

    if (FAILED(m_pDevice->CreateBuffer(&VertexBufferDesc, &VertexInitialData, &m_pVB)))
        return E_FAIL;

 
    D3D11_SUBRESOURCE_DATA          IndexInitialData{
      .pSysMem = pIndices.get(),
    };

    if (FAILED(m_pDevice->CreateBuffer(&IndexBufferDesc, &IndexInitialData, &m_pIB)))
        return E_FAIL;

    m_pIndices = pIndices;

#pragma endregion

    CloseHandle(hFile);

	return S_OK;
}

HRESULT CVIBuffer_Terrain::Initialize(void* pArg)
{
	return S_OK;
}

bool_t CVIBuffer_Terrain::Picking(fmatrix_t WorldMatrix, _Out_ float3_t* pPickedPos)
{
    vector_t    vRayPos, vRayDir;
    CGameInstance::Get().Transform_Picking_ToLocalSpace(XMMatrixInverse(nullptr, WorldMatrix), vRayPos, vRayDir);

    f32_t       fDist = {};
    f32_t       fMinDist = FLT_MAX; // FLT_MAX : float이 가질 수 있는 가장 큰 값
    bool_t      isPicked = false;

    for (uint32_t i = 0; i < m_iNumIndices; i += 3)
    {
        vector_t    vPointA = XMLoadFloat3(&m_pVertexPositions[m_pIndices[i]]);
        vector_t    vPointB = XMLoadFloat3(&m_pVertexPositions[m_pIndices[i + 1]]);
        vector_t    vPointC = XMLoadFloat3(&m_pVertexPositions[m_pIndices[i + 2]]);


        /* Intersects : 광선 교차 여부 판별 함수 */
        if (TriangleTests::Intersects(vRayPos, vRayDir, vPointA, vPointB, vPointC, fDist))
        {
            if (fDist < fMinDist)
            {
                fMinDist = fDist;
                isPicked = true;
            }
        }
    }

    if (false == isPicked)
        return false;

    /* 로컬 공간에서 맞은 점 -> 월드 공간으로 */
    vector_t    vPickedPos = vRayPos + vRayDir * fMinDist;
    XMStoreFloat3(pPickedPos, XMVector3TransformCoord(vPickedPos, WorldMatrix));

    return true;
}

bool_t CVIBuffer_Terrain::Get_Height(fmatrix_t WorldMatrix, const float3_t& vWorldPos, _Out_ f32_t* pHeight)
{
    /* 1. 월드 위치 -> 지형의 로컬 위치 */
    float3_t    vLocalPos = {};
    XMStoreFloat3(&vLocalPos, XMVector3TransformCoord(XMLoadFloat3(&vWorldPos), XMMatrixInverse(nullptr, WorldMatrix)));

    /* 2. 지형 밖이면 높이를 구할 수 없다 */
    if (vLocalPos.x < 0.f || vLocalPos.x >= m_iNumVerticesX - 1.f ||
        vLocalPos.z < 0.f || vLocalPos.z >= m_iNumVerticesZ - 1.f)
        return false;

    /* 3. 몇 번째 칸인지(정수), 그 칸 안의 어디인지(0 ~ 1) */
    uint32_t    iX = static_cast<uint32_t>(vLocalPos.x);
    uint32_t    iZ = static_cast<uint32_t>(vLocalPos.z);
    f32_t       fX = vLocalPos.x - iX;
    f32_t       fZ = vLocalPos.z - iZ;

    /* 4. 칸의 네 모서리 높이 */
    uint32_t    iIndex = iZ * m_iNumVerticesX + iX;

    f32_t       fLB = m_pVertexPositions[iIndex].y;                         /* 왼쪽 아래 */
    f32_t       fRB = m_pVertexPositions[iIndex + 1].y;                     /* 오른쪽 아래 */
    f32_t       fLT = m_pVertexPositions[iIndex + m_iNumVerticesX].y;       /* 왼쪽 위 */
    f32_t       fRT = m_pVertexPositions[iIndex + m_iNumVerticesX + 1].y;   /* 오른쪽 위 */

    /* 5. 칸은 삼각형 두 개이므로, 어느 쪽인지에 따라 계산한다 */
    if (fX + fZ > 1.f)
        vLocalPos.y = fRT + (fLT - fRT) * (1.f - fX) + (fRB - fRT) * (1.f - fZ);
    else
        vLocalPos.y = fLB + (fRB - fLB) * fX + (fLT - fLB) * fZ;

    /* 6. 다시 월드로 바꿔 높이만 돌려준다 */
    *pHeight = XMVectorGetY(XMVector3TransformCoord(XMLoadFloat3(&vLocalPos), WorldMatrix));

    return true;
}

shared_ptr<CVIBuffer_Terrain> CVIBuffer_Terrain::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const wchar_t* pHeightMapFilePath)
{
    auto    pInstance = shared_ptr<CVIBuffer_Terrain>(new CVIBuffer_Terrain(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype(pHeightMapFilePath)))
    {
        MSG_BOX("Failed to Created : CVIBuffer_Terrain");
        pInstance.reset();
    }

    return pInstance;
}


shared_ptr<CPrototype> CVIBuffer_Terrain::Clone(void* pArg)
{
    auto    pInstance = shared_ptr<CVIBuffer_Terrain>(new CVIBuffer_Terrain(*this));

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX("Failed to Cloned : CVIBuffer_Terrain");
        pInstance.reset();
    }

    return pInstance;
}


