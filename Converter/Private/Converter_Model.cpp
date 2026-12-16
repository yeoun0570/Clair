#include "Converter_Model.h"

CConverter_Model::CConverter_Model()
{
}

bool_t CConverter_Model::Convert_Model(const char* pFilePath, const char* pSavePath, MODEL eType, fmatrix_t PreTransformMatrix, const char* pRootRefFilePath)
{
    Assimp::Importer    Importer;

    /* 엔진과 같은 플래그 (Model.cpp:64) + 뼈 가중치를 정점당 최대 4개로 정리(aiProcess_LimitBoneWeights) */
    uint32_t            iFlag = aiProcess_ConvertToLeftHanded | aiProcessPreset_TargetRealtime_Fast | aiProcess_LimitBoneWeights;

    if (MODEL::NONANIM == eType)
        iFlag |= aiProcess_PreTransformVertices;

    /* aiProcess_LimitBoneWeights 의 한도를 4(기본값) → 8 로 바꾼다. ReadFile 보다 먼저 설정해야 적용된다. */
    Importer.SetPropertyInteger(AI_CONFIG_PP_LBW_MAX_WEIGHTS, 8);

    const aiScene* pAIScene = Importer.ReadFile(pFilePath, iFlag);
    if (nullptr == pAIScene)
    {
        cout << "Load Failed : " << Importer.GetErrorString() << endl;
        return false;
    }
    
    /* 같은 폴더의 xxx.fbx.json 에서 재질 배열을 읽어 둔다 (파일이 없으면 비어 있는 상태) */
    nlohmann::json      JsonMaterials;
    {
        ifstream        JsonFile(string(pFilePath) + ".json");
        if (JsonFile.is_open())
            JsonMaterials = nlohmann::json::parse(JsonFile)["materials"];
    }

    /* 1. 파일 개방 */
    HANDLE  hFile = CreateFileA(pSavePath,
                                GENERIC_WRITE,
                                NULL,
                                NULL,
                                CREATE_ALWAYS,
                                FILE_ATTRIBUTE_NORMAL,
                                NULL);

    if (INVALID_HANDLE_VALUE == hFile)
    {
        cout << "File Open Failed : " << pSavePath << endl;
        return false;
    }

    /* 2. 쓰기 */
    /* [헤더] */
    const char szMagic[4] = { 'C', 'M', 'D', 'L' }; // 매직 넘버(Clair Model의 약자), 매직 넘버는 내가 만든 파일이라는 것을 표시
    Write_Bytes(hFile, szMagic, sizeof szMagic);
    Write(hFile, static_cast<uint32_t>(1));         // 버전
    Write(hFile, ETOUI(eType));                     // 모델 타입


    /* [뼈] */
    vector<BONE_DATA>   Bones;
    Ready_Bones(pAIScene->mRootNode, -1, Bones);

    /* [루트 보정] 메시 없는 Skeleton 은 Assimp 가 RootNode 에 축 변환을 넣지 않아서 파츠들과 RootNode가 다르다.
    그러므로 파츠들이 Skeleton을 참조할 수 있게 파츠의 RootNode를 Skeleton의 RootNode와 같게 만들기 위하여 참조 파일(파츠)의 RootNode 행렬로 덮어쓴다 */
    if (nullptr != pRootRefFilePath)
    {
        Assimp::Importer    RefImporter;
        const aiScene* pRefScene = RefImporter.ReadFile(pRootRefFilePath, iFlag);
        if (nullptr == pRefScene)
        {
            cout << "Root Ref Load Failed : " << RefImporter.GetErrorString() << endl;
            CloseHandle(hFile);
            return false;
        }

        /* Ready_Bones 와 동일하게 전치한다. */
        memcpy(&Bones[0].TransformationMatrix, &pRefScene->mRootNode->mTransformation, sizeof(XMFLOAT4X4));
        XMStoreFloat4x4(&Bones[0].TransformationMatrix, XMMatrixTranspose(XMLoadFloat4x4(&Bones[0].TransformationMatrix)));
    }

    Write_Bones(hFile, Bones);

    /* [메시] */
    Write(hFile, pAIScene->mNumMeshes);
    for (uint32_t i = 0; i < pAIScene->mNumMeshes; ++i)
    {
        if (MODEL::NONANIM == eType)
        {
            /* 실패할 경우 */
            Write_Mesh_ForNonAnim(hFile, pAIScene->mMeshes[i], PreTransformMatrix);
            continue;
        }

        if (false == Write_Mesh_ForAnim(hFile, pAIScene->mMeshes[i], Bones))
        {
            /* 실패할 경우 */
            CloseHandle(hFile);
            return false;
        }
    }

    /* [재질] */
    Write(hFile, pAIScene->mNumMaterials);
    for (uint32_t i = 0; i < pAIScene->mNumMaterials; ++i)
    {
        /* 같은 번호의 json 재질과 짝짓는다. 이름이 다르면 쓰지 않고 기본값으로 저장 */
        nlohmann::json  JsonMaterial;
        if (i < JsonMaterials.size())
        {
            if (JsonMaterials[i]["name"].get<string>() == pAIScene->mMaterials[i]->GetName().C_Str())
                JsonMaterial = JsonMaterials[i];
            else
                cout << "Material Name Mismatch : " << i << endl;
        }

        if (false == Write_Material(hFile, pAIScene->mMaterials[i], pFilePath, JsonMaterial))
        {
            /* 실패할 경우 */
            CloseHandle(hFile);
            return false;
        }
    }

    /* 디버깅 */
    cout << "Model Saved : " << pSavePath << endl;
    cout << "Bones : " << Bones.size() 
        << ", Meshes : " << pAIScene->mNumMeshes
        << ", Materials : " << pAIScene->mNumMaterials << endl;
    cout << "Size  : " << GetFileSize(hFile, nullptr) << " bytes" << endl << endl;

    /* 3. 파일 소멸 */
    CloseHandle(hFile);

    return true;
}


#pragma region BONE
/* CModel::Ready_Bones 와 같은 순서(깊이 우선)로 모은다. */
void CConverter_Model::Ready_Bones(const aiNode* pAINode, int32_t iParentIndex, vector<BONE_DATA>& Bones)
{
    BONE_DATA       Bone{};

    strcpy_s(Bone.szName, pAINode->mName.C_Str());
    Bone.iParentIndex = iParentIndex;

    /* CBone::Initialize 와 동일하게 전치(XMMatrixTranspose)한다. */
    memcpy(&Bone.TransformationMatrix, &pAINode->mTransformation, sizeof(XMFLOAT4X4));
    XMStoreFloat4x4(&Bone.TransformationMatrix, XMMatrixTranspose(XMLoadFloat4x4(&Bone.TransformationMatrix)));

    Bones.push_back(Bone);

    int32_t         iBoneIndex = static_cast<int32_t>(Bones.size()) - 1;

    for (uint32_t i = 0; i < pAINode->mNumChildren; ++i)
        Ready_Bones(pAINode->mChildren[i], iBoneIndex, Bones);
}

int32_t CConverter_Model::Find_BoneIndex(const vector<BONE_DATA>& Bones, const char* pName)
{
    for (size_t i = 0; i < Bones.size(); ++i)
    {
        if (0 == strcmp(Bones[i].szName, pName))
            return static_cast<int32_t>(i);
    }

    return -1;
}

void CConverter_Model::Write_Bones(HANDLE hFile, const vector<BONE_DATA>& Bones)
{
    Write(hFile, static_cast<uint32_t>(Bones.size()));


    /* 뼈들을 BONE_DATA에 쓴다. */
    for (auto& Bone : Bones)
    {
        Write_Name(hFile, Bone.szName);
        Write(hFile, Bone.iParentIndex);
        Write(hFile, Bone.TransformationMatrix);
    }
}
#pragma endregion

#pragma region MESH
/* CMesh::Ready_VertexBuffer_ForAnim 과 같은 가공을 한다. */
bool_t CConverter_Model::Write_Mesh_ForAnim(HANDLE hFile, const aiMesh* pAIMesh, const vector<BONE_DATA>& Bones)
{
    uint32_t                iNumVertices = pAIMesh->mNumVertices;
    vector<VTXANIMMESH>     Vertices(iNumVertices);     /* 0으로 초기화된다. (가중치 비교에 필요) */

#pragma region VERTEXBUFFER
    for (uint32_t i = 0; i < iNumVertices; ++i)
    {
        memcpy(&Vertices[i].vPosition, &pAIMesh->mVertices[i], sizeof float3_t);
        memcpy(&Vertices[i].vNormal, &pAIMesh->mNormals[i], sizeof float3_t);
        memcpy(&Vertices[i].vTangent, &pAIMesh->mTangents[i], sizeof float3_t);
        memcpy(&Vertices[i].vBinormal, &pAIMesh->mBitangents[i], sizeof float3_t);
        memcpy(&Vertices[i].vTexcoord, &pAIMesh->mTextureCoords[0][i], sizeof float2_t);
    }

    vector<int32_t>         BoneIndices;
    vector<float4x4_t>      OffsetMatrices;

    for (uint32_t i = 0; i < pAIMesh->mNumBones; ++i)
    {
        aiBone* pAIBone = pAIMesh->mBones[i];

        float4x4_t      OffsetMatrix{};
        memcpy(&OffsetMatrix, &pAIBone->mOffsetMatrix, sizeof(float4x4_t));
        XMStoreFloat4x4(&OffsetMatrix,
            XMMatrixTranspose(XMLoadFloat4x4(&OffsetMatrix)));
        OffsetMatrices.push_back(OffsetMatrix);

        int32_t         iBoneIndex = Find_BoneIndex(Bones, pAIBone->mName.C_Str());

        if (-1 == iBoneIndex)
        {
            cout << "Bone Not Found : " << pAIBone->mName.C_Str() << endl;
            return false;
        }

        BoneIndices.push_back(iBoneIndex);

        for (uint32_t j = 0; j < pAIBone->mNumWeights; ++j)
        {
            auto& Vertex = Vertices[pAIBone->mWeights[j].mVertexId];
            float           fWeight = pAIBone->mWeights[j].mWeight;

            if (0 == Vertex.vBlendWeight.x)
            {
                Vertex.vBlendIndex.x = i;
                Vertex.vBlendWeight.x = fWeight;
            }
            else if (0 == Vertex.vBlendWeight.y)
            {
                Vertex.vBlendIndex.y = i;
                Vertex.vBlendWeight.y = fWeight;
            }
            else if (0 == Vertex.vBlendWeight.z)
            {
                Vertex.vBlendIndex.z = i;
                Vertex.vBlendWeight.z = fWeight;
            }
            else if (0 == Vertex.vBlendWeight.w)
            {
                Vertex.vBlendIndex.w = i;
                Vertex.vBlendWeight.w = fWeight;
            }

            /* 5~8번째 */
            else if (0 == Vertex.vBlendWeight2.x)
            {
                Vertex.vBlendIndex2.x = i;
                Vertex.vBlendWeight2.x = fWeight;
            }
            else if (0 == Vertex.vBlendWeight2.y)
            {
                Vertex.vBlendIndex2.y = i;
                Vertex.vBlendWeight2.y = fWeight;
            }
            else if (0 == Vertex.vBlendWeight2.z)
            {
                Vertex.vBlendIndex2.z = i;
                Vertex.vBlendWeight2.z = fWeight;
            }
            else
            {
                Vertex.vBlendIndex2.w = i;
                Vertex.vBlendWeight2.w = fWeight;
            }
        }
    }
#pragma endregion

#pragma region INDEXBUFFER
    uint32_t                iNumIndices = pAIMesh->mNumFaces * 3;
    vector<uint32_t>        Indices;
    Indices.reserve(iNumIndices);

    for (uint32_t i = 0; i < pAIMesh->mNumFaces; ++i)
    {
        Indices.push_back(pAIMesh->mFaces[i].mIndices[0]);
        Indices.push_back(pAIMesh->mFaces[i].mIndices[1]);
        Indices.push_back(pAIMesh->mFaces[i].mIndices[2]);
    }
#pragma endregion

    /* 쓰기 : 머티리얼 인덱스 → 정점 → 인덱스 → 뼈 */
    Write(hFile, pAIMesh->mMaterialIndex); // 메시가 몇번 재질을 사용하는지 기억하기 위해 저장

    Write(hFile, iNumVertices); // 메시의 정점 개수 기억하기
    Write_Bytes(hFile, Vertices.data(), sizeof(VTXANIMMESH) * iNumVertices); // 정점 저장

    Write(hFile, iNumIndices); // 메시의 인덱스 개수 기억하기
    Write_Bytes(hFile, Indices.data(), sizeof(uint32_t) * iNumIndices); // 인덱스 저장

    Write(hFile, static_cast<uint32_t>(BoneIndices.size()));
    for (size_t i = 0; i < BoneIndices.size(); ++i)
    {
        /* Write_Bones와 다르게 전체 뼈대에서의 번호 + 오프셋 행렬 저장 */
        Write(hFile, BoneIndices[i]);       
        Write(hFile, OffsetMatrices[i]);
    }

    return true;
}

void CConverter_Model::Write_Mesh_ForNonAnim(HANDLE hFile, const aiMesh* pAIMesh, fmatrix_t PreTransformMatrix)
{
    uint32_t                iNumVertices = pAIMesh->mNumVertices;
    vector<VTXMESH>     Vertices(iNumVertices);     /* 0으로 초기화된다. (가중치 비교에 필요) */

#pragma region VERTEXBUFFER
    for (uint32_t i = 0; i < iNumVertices; i++)
    {
        memcpy(&Vertices[i].vPosition, &pAIMesh->mVertices[i], sizeof float3_t);
        XMStoreFloat3(&Vertices[i].vPosition,
            XMVector3TransformCoord(XMLoadFloat3(&Vertices[i].vPosition), PreTransformMatrix));

        memcpy(&Vertices[i].vNormal, &pAIMesh->mNormals[i], sizeof float3_t);
        XMStoreFloat3(&Vertices[i].vNormal,
            XMVector3TransformNormal(XMLoadFloat3(&Vertices[i].vNormal), PreTransformMatrix));

        memcpy(&Vertices[i].vTangent, &pAIMesh->mTangents[i], sizeof float3_t);
        XMStoreFloat3(&Vertices[i].vTangent,
            XMVector3TransformNormal(XMLoadFloat3(&Vertices[i].vTangent), PreTransformMatrix));

        memcpy(&Vertices[i].vBinormal, &pAIMesh->mBitangents[i], sizeof float3_t);
        XMStoreFloat3(&Vertices[i].vBinormal,
            XMVector3TransformNormal(XMLoadFloat3(&Vertices[i].vBinormal), PreTransformMatrix));

        memcpy(&Vertices[i].vTexcoord, &pAIMesh->mTextureCoords[0][i], sizeof float2_t);
    }
#pragma endregion

#pragma region INDEXBUFFER
    uint32_t                iNumIndices = pAIMesh->mNumFaces * 3;
    vector<uint32_t>        Indices;
    Indices.reserve(iNumIndices);

    for (uint32_t i = 0; i < pAIMesh->mNumFaces; ++i)
    {
        Indices.push_back(pAIMesh->mFaces[i].mIndices[0]);
        Indices.push_back(pAIMesh->mFaces[i].mIndices[1]);
        Indices.push_back(pAIMesh->mFaces[i].mIndices[2]);
    }
#pragma endregion

    /* 쓰기 : 머티리얼 인덱스 → 정점 → 인덱스 → 뼈 */
    Write(hFile, pAIMesh->mMaterialIndex); // 메시가 몇번 재질을 사용하는지 기억하기 위해 저장

    Write(hFile, iNumVertices); // 메시의 정점 개수 기억하기
    Write_Bytes(hFile, Vertices.data(), sizeof(VTXMESH) * iNumVertices); // 정점 저장

    Write(hFile, iNumIndices); // 메시의 인덱스 개수 기억하기
    Write_Bytes(hFile, Indices.data(), sizeof(uint32_t) * iNumIndices); // 인덱스 저장

    Write(hFile, static_cast<uint32_t>(0));     /* NONANIM 은 메시별 뼈 없음 */
}
#pragma endregion

#pragma region MATERIAL
bool_t CConverter_Model::Write_Material(HANDLE hFile, const aiMaterial* pAIMaterial, const char_t* pModelFilePath, const nlohmann::json& JsonMaterial)
{
    /* CMaterial::Initialize 와 같은 규칙 */

    for (uint32_t i = 0; i < AI_TEXTURE_TYPE_MAX; i++)
    {
        uint32_t    iNumTextures = pAIMaterial->GetTextureCount(static_cast<aiTextureType>(i));
        Write(hFile, iNumTextures);

        for (uint32_t j = 0; j < iNumTextures; j++)
        {
            aiString        strTextureFilePath = {};

            if (FAILED(pAIMaterial->GetTexture(static_cast<aiTextureType>(i), j, &strTextureFilePath)))
            {
                /* 실패할 경우 */
                CloseHandle(hFile);
                return false;
            }

            char_t          szDrive[MAX_PATH] = { "" };
            char_t          szDir[MAX_PATH] = { "" };
            char_t          szTexDrive[MAX_PATH] = { "" };
            char_t          szTexDir[MAX_PATH] = { "" };
            char_t          szFileName[MAX_PATH] = { "" };
            char_t          szEXT[MAX_PATH] = { "" };

            _splitpath_s(pModelFilePath, szDrive, MAX_PATH, szDir, MAX_PATH, nullptr, 0, nullptr, 0);
            _splitpath_s(strTextureFilePath.C_Str(), szTexDrive, MAX_PATH, szTexDir, MAX_PATH, szFileName, MAX_PATH, szEXT, MAX_PATH);

            char_t          szFullPath[MAX_PATH] = { "" };

            /* 1순위 : FBX 폴더 + 텍스처에 적힌 상대 경로 (예: ..\..\Textures\Verso\xxx.png) */
            if ('\0' == szTexDrive[0])
            {
                strcpy_s(szFullPath, szDrive);
                strcat_s(szFullPath, szDir);
                strcat_s(szFullPath, szTexDir);
                strcat_s(szFullPath, szFileName);
                strcat_s(szFullPath, szEXT);
            }

            /* 2순위 : 파일이 없으면 FBX 폴더 + 파일 이름만 (기존 방식) */
            if ('\0' == szFullPath[0] ||
                INVALID_FILE_ATTRIBUTES == GetFileAttributesA(szFullPath))
            {
                strcpy_s(szFullPath, szDrive);
                strcat_s(szFullPath, szDir);
                strcat_s(szFullPath, szFileName);
                strcat_s(szFullPath, szEXT);
            }

            Write_Name(hFile, szFullPath);
        }
    }

    /* [json 재질 정보] 해석하지 않고 그대로 저장한다. 의미는 셰이더가 해석한다.
       CMaterial::Initialize 가 텍스처 다음에 같은 순서로 읽는다. */
    uint32_t        iType = { 0 };              /* parameters[0] : 1 머리카락, 2 피부, 3 눈 ... */
    uint32_t        iMode = { 1 };
    f32_t           fAlphaCutoff = { 0.3f };
    f32_t           fRoughness = { 1.f };
    f32_t           fMetallic = { 0.f };
    f32_t           fNormalStrength = { 1.f };
    f32_t           Params[40] = {};
    vector<string>  JsonTextures;

    if (JsonMaterial.is_object())
    {
        iMode = JsonMaterial["mode"].get<uint32_t>();
        fAlphaCutoff = JsonMaterial["alphaCutoff"].get<f32_t>();
        fRoughness = JsonMaterial["roughness"].get<f32_t>();
        fMetallic = JsonMaterial["metallic"].get<f32_t>();
        fNormalStrength = JsonMaterial["normalStrength"].get<f32_t>();

        auto& JsonParams = JsonMaterial["parameters"];
        for (uint32_t i = 0; i < 40 && i < JsonParams.size(); ++i)
            Params[i] = JsonParams[i].get<f32_t>();

        iType = static_cast<uint32_t>(Params[0]);

        /* json 텍스처 경로는 Characters 폴더 기준 → FBX 폴더(Characters/캐릭터/종류/)에서 두 단계 위 */
        char_t      szModelDrive[MAX_PATH] = { "" };
        char_t      szModelDir[MAX_PATH] = { "" };
        _splitpath_s(pModelFilePath, szModelDrive, MAX_PATH, szModelDir, MAX_PATH, nullptr, 0, nullptr, 0);
        string      strBase = string(szModelDrive) + szModelDir + "../../";

        for (auto& Texture : JsonMaterial["textures"])
        {
            string  strPath = Texture.get<string>();

            if (false == strPath.empty())
            {
                strPath = strBase + strPath;
                if (INVALID_FILE_ATTRIBUTES == GetFileAttributesA(strPath.c_str()))
                    cout << "Json Texture Not Found : " << strPath << endl;
            }

            JsonTextures.push_back(strPath);    /* 빈 칸도 넣어서 칸 번호(0~9)를 json 과 같게 유지 */
        }
    }

    Write(hFile, iType);
    Write(hFile, iMode);
    Write(hFile, fAlphaCutoff);
    Write(hFile, fRoughness);
    Write(hFile, fMetallic);
    Write(hFile, fNormalStrength);
    Write_Bytes(hFile, Params, sizeof Params);

    Write(hFile, static_cast<uint32_t>(JsonTextures.size()));
    for (auto& strPath : JsonTextures)
        Write_Name(hFile, strPath.c_str());

    return true;
}
#pragma endregion
