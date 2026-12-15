#include "Converter_Model.h"
#include "Converter_Anim.h"

int main()
{
    /* 애니메이션 모델 추가 */
    CConverter_Model    ModelConverter;

    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Verso/Outfits/Default.fbx",
        "Bin/Resources/Data/Characters/Verso/Outfits/Default.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Verso/Faces/Default.fbx",
        "Bin/Resources/Data/Characters/Verso/Faces/Default.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Verso/Hair/Default.fbx",
        "Bin/Resources/Data/Characters/Verso/Hair/Default.model", MODEL::ANIM);

    // 테스트용
    ModelConverter.Convert_Model("Bin/Resources/Models/Fiona/Fiona.fbx",
        "Bin/Resources/Data/Tests/Fiona.model", MODEL::ANIM);

    /* 논애니메이션 모델 추가 */

    // 테스트용
    ModelConverter.Convert_Model("Bin/Resources/Models/ForkLift/ForkLift.fbx",
        "Bin/Resources/Data/Tests/ForkLift.model", MODEL::NONANIM,
        XMMatrixScaling(0.01f, 0.01f, 0.01f) * XMMatrixRotationY(XMConvertToRadians(180.f)));


    /* 애니메이션 추가 */
    CConverter_Anim     AnimConverter;

    AnimConverter.Convert_Anim("Bin/Resources/Models/Characters/Verso/Animations/Verso_Idle_Base.fbx",
                               "Bin/Resources/Data/Characters/Verso/Animations/Verso_Idle_Base.anim");

    return 0;
}