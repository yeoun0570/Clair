#include "Converter_Model.h"
#include "Converter_Anim.h"

int main()
{
    /* 애니메이션 모델 추가 */
    CConverter_Model    ModelConverter;

#pragma region VERSO_MODEL
    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Verso/Outfits/Default.fbx",
        "Bin/Resources/Data/Characters/Verso/Outfits/Default.model", MODEL::ANIM);
    
    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Verso/Faces/Default.fbx",
        "Bin/Resources/Data/Characters/Verso/Faces/Default.model", MODEL::ANIM);
    
    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Verso/Hair/Default.fbx",
        "Bin/Resources/Data/Characters/Verso/Hair/Default.model", MODEL::ANIM);
#pragma endregion

#pragma region MAELLE_MODEL
    /* 뼈만 있는 리더용 모델 (Skeleton, 메시 0개) */
    /* Outfits/Default.fbx 와 동일한 RootNode 갖게하기 */
    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Maelle/Skeleton.fbx",
        "Bin/Resources/Data/Characters/Maelle/Skeleton.model", MODEL::ANIM,
        XMMatrixIdentity(), "Bin/Resources/Models/Characters/Maelle/Outfits/Default.fbx");
    
    /* 의상 */
    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Maelle/Outfits/Default.fbx",
        "Bin/Resources/Data/Characters/Maelle/Outfits/Default.model", MODEL::ANIM);
    
    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Maelle/Outfits/bikini.fbx",
        "Bin/Resources/Data/Characters/Maelle/Outfits/bikini.model", MODEL::ANIM);
    
    
    /* 얼굴 */
    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Maelle/Faces/Default.fbx",
        "Bin/Resources/Data/Characters/Maelle/Faces/Default.model", MODEL::ANIM);
    
    
    /* 헤어 */
    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Maelle/Hair/Default.fbx",
        "Bin/Resources/Data/Characters/Maelle/Hair/Default.model", MODEL::ANIM);
    
    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Maelle/Hair/clea.fbx",
        "Bin/Resources/Data/Characters/Maelle/Hair/clea.model", MODEL::ANIM);
#pragma endregion

#pragma region TESTS_ANIM_MODEL
    // 테스트용
    ModelConverter.Convert_Model("Bin/Resources/Models/Fiona/Fiona.fbx",
        "Bin/Resources/Data/Tests/Fiona.model", MODEL::ANIM);
#pragma endregion

    /* 논애니메이션 모델 추가 */
#pragma region TESTS_NONANIM_MODEL
    // 테스트용
    ModelConverter.Convert_Model("Bin/Resources/Models/ForkLift/ForkLift.fbx",
        "Bin/Resources/Data/Tests/ForkLift.model", MODEL::NONANIM,
        XMMatrixScaling(0.01f, 0.01f, 0.01f) * XMMatrixRotationY(XMConvertToRadians(180.f)));
#pragma endregion


    /* 애니메이션 추가 */
    CConverter_Anim     AnimConverter;
#pragma region VERSO_ANIM
    AnimConverter.Convert_Anim("Bin/Resources/Models/Characters/Verso/Animations/Verso_Idle_Base.fbx",
        "Bin/Resources/Data/Characters/Verso/Animations/Verso_Idle_Base.anim");
#pragma endregion

#pragma region MAELLE_ANIM
    AnimConverter.Convert_Anim("Bin/Resources/Models/Characters/Maelle/Animations/Maelle_Idle-Base.fbx",
        "Bin/Resources/Data/Characters/Maelle/Animations/Maelle_Idle_Base.anim");

    AnimConverter.Convert_Anim("Bin/Resources/Models/Characters/Maelle/Animations/Maelle_Sprint_V2.fbx",
        "Bin/Resources/Data/Characters/Maelle/Animations/Maelle_Sprint_V2.anim");
#pragma endregion

    return 0;
}