#include "Converter_Anim.h"

CConverter_Anim::CConverter_Anim()
{
}

bool_t CConverter_Anim::Convert_Anim(const char* pFilePath, const char* pSavePath)
{
    Assimp::Importer    Importer;

    /* 엔진과 같은 플래그 (Model.cpp:64) + 뼈 가중치를 정점당 최대 4개로 정리(aiProcess_LimitBoneWeights) */
    uint32_t            iFlag = aiProcess_ConvertToLeftHanded | aiProcessPreset_TargetRealtime_Fast | aiProcess_LimitBoneWeights;

    const aiScene* pAIScene = Importer.ReadFile(pFilePath, iFlag);
    if (nullptr == pAIScene)
    {
        cout << "Load Failed : " << Importer.GetErrorString() << endl;
        return false;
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
    const char szMagic[4] = { 'C', 'A', 'N', 'M' }; // 매직 넘버(Clair Anim의 약자), 매직 넘버는 내가 만든 파일이라는 것을 표시
    Write_Bytes(hFile, szMagic, sizeof szMagic);
    Write(hFile, static_cast<uint32_t>(1));         // 버전


    /* [애니메이션] */
    /* 애니메이션 FBX 하나에 애니메이션 하나라고 가정하고 0번만 저장한다. */
    if (0 == pAIScene->mNumAnimations)
    {
        cout << "No Animation : " << pFilePath << endl;
        CloseHandle(hFile);
        return false;
    }
    if (1 < pAIScene->mNumAnimations)
        cout << "[Warning] Animations : " << pAIScene->mNumAnimations << " (0번만 저장)" << endl;

    const aiAnimation* pAIAnimation = pAIScene->mAnimations[0];

    /* CAnimation::Initialize 와 같은 값 */
    Write_Name(hFile, pAIAnimation->mName.C_Str());
    Write(hFile, static_cast<float>(pAIAnimation->mDuration));
    Write(hFile, static_cast<float>(pAIAnimation->mTicksPerSecond));


    /* [채널] */
    Write(hFile, pAIAnimation->mNumChannels);
    for (uint32_t i = 0; i < pAIAnimation->mNumChannels; ++i)
        Write_Channel(hFile, pAIAnimation->mChannels[i]);



    /* 디버깅 */
    cout << "Name : " << pAIAnimation->mName.C_Str()
        << ", Duration : " << pAIAnimation->mDuration
        << ", TickPerSecond : " << pAIAnimation->mTicksPerSecond
        << ", Channels : " << pAIAnimation->mNumChannels << endl << endl;



    /* 3. 파일 소멸 */
    CloseHandle(hFile);

	return true;
}

void CConverter_Anim::Write_Channel(HANDLE hFile, const aiNodeAnim* pAIChannel)
{
    uint32_t iNumKeyFrames  = max(pAIChannel->mNumScalingKeys, pAIChannel->mNumRotationKeys);
    iNumKeyFrames           = max(iNumKeyFrames, pAIChannel->mNumPositionKeys);

    /* 검사 : 크기·회전·위치 키의 개수와 시간이 모두 같은지 (KEYFRAME 하나로 합쳐도 되는지) */
    bool_t      isMismatch = (pAIChannel->mNumScalingKeys != pAIChannel->mNumRotationKeys ||
        pAIChannel->mNumRotationKeys != pAIChannel->mNumPositionKeys);

    for (uint32_t i = 0; false == isMismatch && i < iNumKeyFrames; ++i)
    {
        if (pAIChannel->mScalingKeys[i].mTime != pAIChannel->mRotationKeys[i].mTime ||
            pAIChannel->mRotationKeys[i].mTime != pAIChannel->mPositionKeys[i].mTime)
            isMismatch = true;
    }

    if (isMismatch)
    {
        cout << "[Warning] Key Mismatch : " << pAIChannel->mNodeName.C_Str()
            << " (S " << pAIChannel->mNumScalingKeys
            << ", R " << pAIChannel->mNumRotationKeys
            << ", P " << pAIChannel->mNumPositionKeys << ")" << endl;
    }

    vector<KEYFRAME>    KeyFrames;
    KeyFrames.reserve(iNumKeyFrames);

    float3_t        vScale{};
    float4_t        vRotation{};
    float3_t        vPosition{};

    for (uint32_t i = 0; i < iNumKeyFrames; i++)
    {
        KEYFRAME        KeyFrame{};

        if (i < pAIChannel->mNumScalingKeys)
        {
            memcpy(&vScale, &pAIChannel->mScalingKeys[i].mValue, sizeof float3_t);
            KeyFrame.fTrackPosition = pAIChannel->mScalingKeys[i].mTime;
        }

        if (i < pAIChannel->mNumRotationKeys)
        {
            // memcpy(&vRotation, &pAIChannel->mRotationKeys[i], sizeof float4_t);
            vRotation.x = pAIChannel->mRotationKeys[i].mValue.x;
            vRotation.y = pAIChannel->mRotationKeys[i].mValue.y;
            vRotation.z = pAIChannel->mRotationKeys[i].mValue.z;
            vRotation.w = pAIChannel->mRotationKeys[i].mValue.w;

            KeyFrame.fTrackPosition = pAIChannel->mRotationKeys[i].mTime;
        }

        if (i < pAIChannel->mNumPositionKeys)
        {
            memcpy(&vPosition, &pAIChannel->mPositionKeys[i].mValue, sizeof float3_t);
            KeyFrame.fTrackPosition = pAIChannel->mPositionKeys[i].mTime;
        }

        KeyFrame.vScale = vScale;
        KeyFrame.vRotation = vRotation;
        KeyFrame.vPosition = vPosition;

        KeyFrames.push_back(KeyFrame);
    }

    /* 쓰기 : 뼈 이름 → 키프레임 개수 → 키프레임 배열 */
    Write_Name(hFile, pAIChannel->mNodeName.C_Str());
    Write(hFile, iNumKeyFrames);
    Write_Bytes(hFile, KeyFrames.data(), sizeof(KEYFRAME) * iNumKeyFrames);
}
