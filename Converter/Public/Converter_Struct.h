#pragma once

typedef struct tagBoneData
{
    char            szName[MAX_PATH];       // 뼈의 이름
    int32_t         iParentIndex;           // 부모 뼈의 인덱스 번호
    XMFLOAT4X4      TransformationMatrix;   // 부모 뼈 기준의 로컬 행렬(나중에 Combined랑 결합해서 최종 계산시킬 행렬)
}BONE_DATA;