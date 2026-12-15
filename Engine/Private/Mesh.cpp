#include "Mesh.h"

#include "Model.h"
#include "Bone.h"
#include "GameInstance.h"

CMesh::CMesh(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CVIBuffer{ pDevice, pContext }
{
}

HRESULT CMesh::Initialize_Prototype(MODEL eType, HANDLE hFile)
{
    m_pCB = CConstantBuffer::Create(m_pDevice, m_pContext, m_BoneMatrices, sizeof float4x4_t * 512);
    if (nullptr == m_pCB)
        return E_FAIL;

#pragma region PUBLIC

    m_iNumVertexBuffers = 1;
    m_iIndexStride = 4;
    m_eIndexFormat = DXGI_FORMAT_R32_UINT;
    m_ePrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    m_iVertexStride = (MODEL::NONANIM == eType) ? sizeof(VTXMESH) : sizeof(VTXANIMMESH);

#pragma endregion

#pragma region READ_MESH
    /* 순서: 재질 인덱스 → 정점 수 → 정점들 → 인덱스 수 → 인덱스들 → 뼈 수 → (뼈 번호, Offset) × 뼈 수 */

   /* [재질 인덱스] */
    if (!Read(hFile, m_iMaterialIndex))
        return E_FAIL;

    /* [정점] */

    if (!Read(hFile, m_iNumVertices))
        return E_FAIL;

    vector<VTXMESH> Vertices(m_iNumVertices);
    vector<VTXANIMMESH> AnimVertices(m_iNumVertices);

    if (MODEL::NONANIM == eType)
    {
        if (!Read_Bytes(hFile, Vertices.data(), m_iVertexStride * m_iNumVertices))
            return E_FAIL;
    }

    else if (MODEL::ANIM == eType)
    {
        if (!Read_Bytes(hFile, AnimVertices.data(), m_iVertexStride * m_iNumVertices))
            return E_FAIL;
    }

    /* [인덱스] */
    if (!Read(hFile, m_iNumIndices))
        return E_FAIL;

    vector<uint32_t> Indices(m_iNumIndices);
    if (!Read_Bytes(hFile, Indices.data(), sizeof(uint32_t) * m_iNumIndices))
        return E_FAIL;

    /* [메쉬가 쓰는 뼈] NONANIM이면 0이라서 반복문을 그냥 지나감 */

    if (!Read(hFile, m_iNumBones))
        return E_FAIL;

    for (uint32_t i = 0; i < m_iNumBones; ++i)
    {
        int32_t     iBoneIndex = {};
        float4x4_t  OffsetMatrix = {};

        if (!Read(hFile, iBoneIndex) || !Read(hFile, OffsetMatrix))
            return E_FAIL;

        m_iBoneIndices.push_back(iBoneIndex);
        m_OffsetMatrices.push_back(OffsetMatrix);
    }
#pragma endregion

#pragma region VERTEXBUFFER
    D3D11_BUFFER_DESC       VertexBufferDesc{};
    VertexBufferDesc.ByteWidth = m_iVertexStride * m_iNumVertices;
    VertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    VertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    VertexBufferDesc.CPUAccessFlags = 0;
    VertexBufferDesc.MiscFlags = 0;
    VertexBufferDesc.StructureByteStride = m_iVertexStride;

    D3D11_SUBRESOURCE_DATA          VertexInitialData {};

    if (eType == MODEL::NONANIM)
        VertexInitialData.pSysMem = Vertices.data();
    
    else
        VertexInitialData.pSysMem = AnimVertices.data();

    if (FAILED(m_pDevice->CreateBuffer(&VertexBufferDesc, &VertexInitialData, &m_pVB)))
        return E_FAIL;
#pragma endregion

#pragma region INDEXBUFFER
    D3D11_BUFFER_DESC       IndexBufferDesc{};
    IndexBufferDesc.ByteWidth = m_iIndexStride * m_iNumIndices;
    IndexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    IndexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    IndexBufferDesc.CPUAccessFlags = 0;
    IndexBufferDesc.MiscFlags = 0;
    IndexBufferDesc.StructureByteStride = m_iIndexStride;

    D3D11_SUBRESOURCE_DATA          IndexInitialData{
        .pSysMem = Indices.data(),
    };

    if (FAILED(m_pDevice->CreateBuffer(&IndexBufferDesc, &IndexInitialData, &m_pIB)))
        return E_FAIL;
#pragma endregion

    return S_OK;
}

HRESULT CMesh::Initialize(void* pArg)
{
    return S_OK;
}

HRESULT CMesh::Bind_BoneMatrix_VertexShader(const vector<shared_ptr<CBone>>& Bones, uint32_t iSlot)
{
    uint32_t        iBoneIndex = {};

    for (auto& iIndex : m_iBoneIndices)
    {        
        XMStoreFloat4x4(&m_BoneMatrices[iBoneIndex],
            XMLoadFloat4x4(&m_OffsetMatrices[iBoneIndex]) * 
            Bones[iIndex]->Get_CombinedTransformationMatrix());
        
        ++iBoneIndex;
    }


    m_pCB->Update(m_BoneMatrices, sizeof float4x4_t * 512);

    m_pCB->Bind_VertexShader(iSlot);

    return S_OK;
}

shared_ptr<CMesh> CMesh::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, MODEL eType, HANDLE hFile)
{
    auto    pInstance = shared_ptr<CMesh>(new CMesh(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype(eType, hFile)))
    {
        MSG_BOX("Failed to Created : CMesh");
        pInstance.reset();
    }

    return pInstance;
}


shared_ptr<CPrototype> CMesh::Clone(void* pArg)
{
    auto    pInstance = shared_ptr<CMesh>(new CMesh(*this));

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX("Failed to Cloned : CMesh");
        pInstance.reset();
    }

    return pInstance;
}


