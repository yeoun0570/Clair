#include "Converter_Model.h"
#include "Converter_Anim.h"

int main()
{
    /* 애니메이션 모델 추가 */
    CConverter_Model    ModelConverter;
    CConverter_Anim     AnimConverter;

//#pragma region VERSO_MODEL
//    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Verso/Outfits/Default.fbx",
//        "Bin/Resources/Data/Characters/Verso/Outfits/Default.model", MODEL::ANIM);
//    
//    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Verso/Faces/Default.fbx",
//        "Bin/Resources/Data/Characters/Verso/Faces/Default.model", MODEL::ANIM);
//    
//    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Verso/Hair/Default.fbx",
//        "Bin/Resources/Data/Characters/Verso/Hair/Default.model", MODEL::ANIM);
//#pragma endregion
//
//#pragma region VERSO_ANIM
//    AnimConverter.Convert_Anim("Bin/Resources/Models/Characters/Verso/Animations/Verso_Idle_Base.fbx",
//        "Bin/Resources/Data/Characters/Verso/Animations/Verso_Idle_Base.anim");
//#pragma endregion
//
//#pragma region MAELLE_MODEL
//    /* 뼈만 있는 리더용 모델 (Skeleton, 메시 0개) */
//    /* Outfits/Default.fbx 와 동일한 RootNode 갖게하기 */
//    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Maelle/Skeleton.fbx",
//        "Bin/Resources/Data/Characters/Maelle/Skeleton.model", MODEL::ANIM,
//        XMMatrixIdentity(), "Bin/Resources/Models/Characters/Maelle/Outfits/Default.fbx");
//    
//    /* 의상 */
//    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Maelle/Outfits/Default.fbx",
//        "Bin/Resources/Data/Characters/Maelle/Outfits/Default.model", MODEL::ANIM);
//    
//    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Maelle/Outfits/bikini.fbx",
//        "Bin/Resources/Data/Characters/Maelle/Outfits/bikini.model", MODEL::ANIM);
//    
//    
//    /* 얼굴 */
//    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Maelle/Faces/Default.fbx",
//        "Bin/Resources/Data/Characters/Maelle/Faces/Default.model", MODEL::ANIM);
//    
//    
//    /* 헤어 */
//    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Maelle/Hair/Default.fbx",
//        "Bin/Resources/Data/Characters/Maelle/Hair/Default.model", MODEL::ANIM);
//    
//    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Maelle/Hair/clea.fbx",
//        "Bin/Resources/Data/Characters/Maelle/Hair/clea.model", MODEL::ANIM);
//#pragma endregion
//
//#pragma region MAELLE_ANIM
//    AnimConverter.Convert_Anim("Bin/Resources/Models/Characters/Maelle/Animations/Maelle_Idle-Base.fbx",
//        "Bin/Resources/Data/Characters/Maelle/Animations/Maelle_Idle_Base.anim");
//
//    AnimConverter.Convert_Anim("Bin/Resources/Models/Characters/Maelle/Animations/Maelle_Sprint_V2.fbx",
//        "Bin/Resources/Data/Characters/Maelle/Animations/Maelle_Sprint_V2.anim");
//#pragma endregion

#pragma region GESTRAL_CHARACTERS_MODEL   /* 11개 */
    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/GestralMerchant_Rig_backpack_Model.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/GestralMerchant_Rig_backpack_Model.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/SK_GestralMerchant_Backpack.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/SK_GestralMerchant_Backpack.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Buff/GestralBuff1.fbx",
        "Bin/Resources/Data/Gestral/Characters/Buff/GestralBuff1.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Cuistot/SK_Gestral_Cuistot_UE5.fbx",
        "Bin/Resources/Data/Gestral/Characters/Cuistot/SK_Gestral_Cuistot_UE5.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Cute/GestralCute.fbx",
        "Bin/Resources/Data/Gestral/Characters/Cute/GestralCute.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Golgra/SK_Golgra.fbx",
        "Bin/Resources/Data/Gestral/Characters/Golgra/SK_Golgra.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Merchant/GestralMerchant1.fbx",
        "Bin/Resources/Data/Gestral/Characters/Merchant/GestralMerchant1.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/SKM_Mime.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/SKM_Mime.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Noco/SK_Noco.fbx",
        "Bin/Resources/Data/Gestral/Characters/Noco/SK_Noco.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Merchant/GestralMerchant_haircut_1.fbx",
        "Bin/Resources/Data/Gestral/Characters/Merchant/GestralMerchant_haircut_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/SM_Mime_Baguette.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/SM_Mime_Baguette.model", MODEL::NONANIM);

#pragma endregion

#pragma region GESTRAL_NPCS_MODEL   /* 70개 */
    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/SK_Gestral_Baby_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SK_Gestral_Baby_UE5.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/SK_Gestral_Buff_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SK_Gestral_Buff_UE5.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/SK_Gestral_Chad_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SK_Gestral_Chad_UE5.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/SK_Gestral_Skinny_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SK_Gestral_Skinny_UE5.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/SK_Gestral_Sumo_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SK_Gestral_Sumo_UE5.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/SK_Gestral_Tall_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SK_Gestral_Tall_UE5.model", MODEL::ANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_10.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_10.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_11.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_11.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_12.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_12.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_13.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_13.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_2.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_3.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_3.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_4.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_4.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_6.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_6.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_7.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_7.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_8.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_8.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Gestral_haircut_9.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Gestral_haircut_9.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Golgra_hair_1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Golgra_hair_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Gestral/Noco_Hair_2_skl.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Noco_Hair_2_skl.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Hair/NPCs/Sirene_Zone/Hair_Sirene_Axon_skl.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Hair_Sirene_Axon_skl.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Lifeguard/SM_LifeGuard_Big.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_LifeGuard_Big.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Baby_parts_1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Baby_parts_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Baby_parts_2.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Baby_parts_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Baby_parts_3.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Baby_parts_3.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Baby_parts_4.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Baby_parts_4.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Baby_parts_5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Baby_parts_5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Baby_parts_7.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Baby_parts_7.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Buff_parts_1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Buff_parts_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Buff_parts_2.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Buff_parts_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Buff_parts_3.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Buff_parts_3.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Buff_parts_4.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Buff_parts_4.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Buff_parts_5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Buff_parts_5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Buff_parts_6.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Buff_parts_6.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Buff_parts_7.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Buff_parts_7.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Chad_parts_1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Chad_parts_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Chad_parts_2.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Chad_parts_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Chad_parts_3.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Chad_parts_3.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Chad_parts_4.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Chad_parts_4.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Chad_parts_5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Chad_parts_5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Chad_parts_6.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Chad_parts_6.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Skinny_parts_1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Skinny_parts_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Skinny_parts_2.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Skinny_parts_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Skinny_parts_3.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Skinny_parts_3.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Skinny_parts_4.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Skinny_parts_4.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Skinny_parts_5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Skinny_parts_5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Skinny_parts_6.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Skinny_parts_6.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Skinny_parts_7.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Skinny_parts_7.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Sumo_parts_1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Sumo_parts_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Sumo_parts_2.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Sumo_parts_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Sumo_parts_3.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Sumo_parts_3.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Sumo_parts_4.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Sumo_parts_4.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Sumo_parts_5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Sumo_parts_5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Sumo_parts_6.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Sumo_parts_6.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Sumo_parts_7.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Sumo_parts_7.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Tall_parts_1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Tall_parts_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Tall_parts_2.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Tall_parts_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Tall_parts_3.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Tall_parts_3.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Tall_parts_4.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Tall_parts_4.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Tall_parts_5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Tall_parts_5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Tall_parts_6.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Tall_parts_6.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Parts/SM_Gestral_Tall_parts_7.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Tall_parts_7.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Pirate/SM_Headband.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Headband.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Pirate/SM_Hook.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Hook.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Pirate/SM_Patch.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Patch.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/SM_Gestral_Baby_Arm_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Baby_Arm_UE5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/SM_Gestral_Baby_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Baby_UE5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/SM_Gestral_Sumo_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/SM_Gestral_Sumo_UE5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Gestral/Sm_Stick_Leg_GestralFighter.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Sm_Stick_Leg_GestralFighter.model", MODEL::NONANIM);

#pragma endregion

#pragma region GESTRAL_ENVIROMENTS_MODEL   /* 626개 */
    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/AncientTreasures/Meshes/SM_Torch_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Torch_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/AncientTreasures/Meshes/SM_WaterPot_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_WaterPot_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/AncientSanctuary/PotatoBag_Tank/shield_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/shield_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/AncientSanctuary/PotatoBag_Tank/SK_Potatobag_Tank_UE5.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SK_Potatobag_Tank_UE5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/AncientSanctuary/PotatoBagBoss/boss_shield.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/boss_shield.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/AncientSanctuary/PotatoBagMage/SK_PotatoBag_Mage_UE5.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SK_PotatoBag_Mage_UE5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/AncientSanctuary/PotatoBagRanger/SK_PotatoBagRanger_UE5.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SK_PotatoBagRanger_UE5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/Forgotten_BattleField/Benisseur/SM_Benisseur_Encent_holder_NoChain_UE5.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Benisseur_Encent_holder_NoChain_UE5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/Forgotten_BattleField/Chalier/Chalier_Helmet.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Chalier_Helmet.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/Forgotten_BattleField/Chalier/Weapons/chalier_sword_Chalier1_Weapon.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/chalier_sword_Chalier1_Weapon.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/Forgotten_BattleField/Chalier/Weapons/SM_Chalier_Hammer_V2.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Chalier_Hammer_V2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/Sirene/Chorale/SM_Chorale_UE5_V0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Chorale_UE5_V0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/YellowForest/Potier/Pot/pot_pot_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/pot_pot_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/YellowForest/Potier/Pot/pot_pot_low_001.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/pot_pot_low_001.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/YellowForest/Potier/Pot/pot_pot_low_002.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/pot_pot_low_002.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/YellowForest/Potier/Pot/pot_pot_low_003.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/pot_pot_low_003.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/YellowForest/Potier/Pot/pot_pot_low_004.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/pot_pot_low_004.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/YellowForest/Potier/Pot/pot_pot_low_005.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/pot_pot_low_005.model", MODEL::NONANIM);

    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Mannequins/Meshes/SKM_Manny_Simple.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SKM_Manny_Simple.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/CircleOfTheSun/meshes/fogsheet_01.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/fogsheet_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_BabyBed_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_BabyBed_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_Bust_02a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bust_02a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_Cabinet_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Cabinet_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_Cabinet_01g.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Cabinet_01g.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_Cabinet_02a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Cabinet_02a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_Cabinet_02b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Cabinet_02b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_FireplacePokerSet_01b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_FireplacePokerSet_01b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_FireplacePokerSet_01g.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_FireplacePokerSet_01g.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_mannequin_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_mannequin_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_Shelf_06.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Shelf_06.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_StandingGlobe_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_StandingGlobe_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_Table_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Table_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_Table_Marble_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Table_Marble_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL1/Meshes/SM_Wheelbarrow_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Wheelbarrow_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL2/Meshes/SM_Book_01c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Book_01c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL2/Meshes/SM_Book_02a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Book_02a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL2/Meshes/SM_Book_02b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Book_02b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL2/Meshes/SM_Book_02c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Book_02c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL2/Meshes/SM_Cabinet_03a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Cabinet_03a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL2/Meshes/SM_Cabinet_03b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Cabinet_03b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL2/Meshes/SM_Cabinet_03c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Cabinet_03c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL2/Meshes/SM_Doll_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Doll_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL2/Meshes/SM_GFClock_01g.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_GFClock_01g.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL2/Meshes/SM_Gramophone_01b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Gramophone_01b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL2/Meshes/SM_Table_06a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Table_06a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL2/Meshes/SM_Trumpet_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Trumpet_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL3/Meshes/SM_Chair_09a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Chair_09a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL4/Meshes/SM_Coat_Hanger_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Coat_Hanger_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL4/Meshes/SM_Lamp_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Lamp_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL4/Meshes/SM_Leather_Chair_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Leather_Chair_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/AtticCombo/Attic_VOL4/Meshes/SM_Table_04a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Table_04a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/FantasyVillage/Meshes/SM_Barrel01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrel01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/FantasyVillage/Meshes/SM_Barrel02.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrel02.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/FantasyVillage/Meshes/SM_Barrel03.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrel03.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/FantasyVillage/Meshes/SM_Barrel04.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrel04.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/FantasyVillage/Meshes/SM_Wagon02.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Wagon02.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/FantasyVillage/Meshes/SM_Wagon03.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Wagon03.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/FantasyVillage/Meshes/SM_WagonWheel01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_WagonWheel01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/FantasyVillage/Meshes/SM_WagonWheel02.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_WagonWheel02.model", MODEL::NONANIM);

    /* LOD 적용안하면 너무 무거운 녀석들 */
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/MegascanTrees/EuropeanBeech/Geometry/PivotPainter/SM_EuropeanBeech_Field_01_PP.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_EuropeanBeech_Field_01_PP.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/MegascanTrees/EuropeanBeech/Geometry/PivotPainter/SM_EuropeanBeech_Forest_01_PP.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_EuropeanBeech_Forest_01_PP.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/MegascanTrees/EuropeanBeech/Geometry/PivotPainter/SM_EuropeanBeech_Forest_02_PP.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_EuropeanBeech_Forest_02_PP.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/MegascanTrees/EuropeanBeech/Geometry/PivotPainter/SM_EuropeanBeech_Forest_03_PP.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_EuropeanBeech_Forest_03_PP.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/MegascanTrees/EuropeanBeech/Geometry/PivotPainter/SM_EuropeanBeech_Forest_04_PP.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_EuropeanBeech_Forest_04_PP.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/MegascanTrees/EuropeanBeech/Geometry/PivotPainter/SM_EuropeanBeech_Forest_05_PP.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_EuropeanBeech_Forest_05_PP.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/MegascanTrees/EuropeanHornbeam/Geometry/PivotPainter/SM_EuropeanHornbeam_Field_01_PP.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_EuropeanHornbeam_Field_01_PP.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/MegascanTrees/EuropeanHornbeam/Geometry/PivotPainter/SM_EuropeanHornbeam_Field_02_PP.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_EuropeanHornbeam_Field_02_PP.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/MegascanTrees/EuropeanHornbeam/Geometry/PivotPainter/SM_EuropeanHornbeam_Sapling_03_PP.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_EuropeanHornbeam_Sapling_03_PP.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/MegascanTrees/EuropeanHornbeam/Geometry/PivotPainter/SM_EuropeanHornbeam_Sapling_04_PP.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_EuropeanHornbeam_Sapling_04_PP.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/MegascanTrees/EuropeanHornbeam/Geometry/PivotPainter/SM_EuropeanHornbeam_Sapling_05_PP.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_EuropeanHornbeam_Sapling_05_PP.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/General/SM_Cart_NN_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Cart_NN_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/General/SM_Fence_Kit_Tall_NN_01f.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Fence_Kit_Tall_NN_01f.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/General/SM_Lumber_Stack_01d.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Lumber_Stack_01d.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Barrels_NN_03a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrels_NN_03a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Bed_NN_02c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bed_NN_02c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Case_NN_01c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Case_NN_01c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Chair_NN_05a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Chair_NN_05a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Chest_NN_02c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Chest_NN_02c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Chest_NN_05c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Chest_NN_05c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Crate_Stacks_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_Stacks_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Crate_Stacks_01g.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_Stacks_01g.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Crate_Stacks_01h.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_Stacks_01h.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Crate_Stacks_01i.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_Stacks_01i.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Crate_Stacks_01j.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_Stacks_01j.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Crate_Stacks_01k.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_Stacks_01k.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Crate_Stacks_01l.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_Stacks_01l.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Crate_Stacks_01m.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_Stacks_01m.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Crate_Stacks_01n.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_Stacks_01n.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Dry_Goods_NN_03b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Dry_Goods_NN_03b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Dry_Goods_NN_03d.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Dry_Goods_NN_03d.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Dry_Goods_NN_03e.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Dry_Goods_NN_03e.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Dry_Goods_NN_03g.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Dry_Goods_NN_03g.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Dry_Goods_NN_04a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Dry_Goods_NN_04a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Dry_Goods_NN_04b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Dry_Goods_NN_04b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Dry_Goods_NN_04c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Dry_Goods_NN_04c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Dry_Goods_NN_04d.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Dry_Goods_NN_04d.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_WagonWheel_NN_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_WagonWheel_NN_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Props/Nanite/SM_Water_Trough_NN_01c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Water_Trough_NN_01c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Structures/Building_Set_05/SM_Crane_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crane_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Structures/Building_Set_05/SM_MillBarn_N_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_MillBarn_N_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Structures/Building_Set_05/SM_MillBarn_S_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_MillBarn_S_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Structures/Building_Set_05/SM_MillPlatform_03a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_MillPlatform_03a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Structures/Building_Set_05/SM_MillPlatform_04a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_MillPlatform_04a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/Northwood/Meshes/Structures/Porch_Set_01/SM_F1_Floor_Porch_50_01e.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_F1_Floor_Porch_50_01e.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Barrel_Powder_NN_01b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrel_Powder_NN_01b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Barrel_Powder_NN_01c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrel_Powder_NN_01c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Barrel_Powder_NN_01d.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrel_Powder_NN_01d.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Barrel_Powder_NN_01e.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrel_Powder_NN_01e.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Barrel_Powder_NN_01f.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrel_Powder_NN_01f.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Cannon_Ball_Box_NN_01c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Cannon_Ball_Box_NN_01c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Cannon_Ball_Box_NN_01f.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Cannon_Ball_Box_NN_01f.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Cannon_Ball_Box_NN_01g.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Cannon_Ball_Box_NN_01g.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Hanging_Ropes_NN_01c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Hanging_Ropes_NN_01c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Hanging_Ropes_NN_01f.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Hanging_Ropes_NN_01f.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Hanging_Ropes_NN_01h.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Hanging_Ropes_NN_01h.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Large_Anchor_Chain_NN_01b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Large_Anchor_Chain_NN_01b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Large_Anchor_NN_01b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Large_Anchor_NN_01b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Rope_Piles_NN_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rope_Piles_NN_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Rope_Piles_NN_01b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rope_Piles_NN_01b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/PiratesAge/VOL2_Ship/Meshes/SM_Rope_Piles_NN_01c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rope_Piles_NN_01c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/ResistanceHoldout/Meshes/Architecture/SM_StreetLamp_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_StreetLamp_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/ResistanceHoldout/Meshes/Props/SM_Chair_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Chair_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/ResistanceHoldout/Meshes/Props/SM_Hammer_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Hammer_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/ResistanceHoldout/Meshes/Props/SM_Sandbag_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Sandbag_01a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/ResistanceHoldout/Meshes/Props/SM_Sandbag_01c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Sandbag_01c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/SeaSideDocks/VOL3_Buoys/Meshes/SM_Glass_Floats_NN_01l.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Glass_Floats_NN_01l.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/SeaSideDocks/VOL3_Buoys/Meshes/SM_Sea_Mine_NN_01a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Sea_Mine_NN_01a.model", MODEL::NONANIM);

    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/EnviroPacks/UltraVolumetrics/Demo/Meshes/SM_Sphere.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_Sphere.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/FX/FX_Leo/Fx/Generic/3D_Assets/SM_ArmRingProxy.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_ArmRingProxy.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/FX/FX_Leo/Fx/Generic/3D_Assets/SM_FX_OptimizedPaintMesh.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_FX_OptimizedPaintMesh.model", MODEL::NONANIM);

    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Houdini/Bake/Sail/HDA_SimulationSail_10340_6898_0_main_geo.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/HDA_SimulationSail_10340_6898_0_main_geo.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Houdini/Bake/Sail/HDA_SimulationSail_10340_6898_0_main_geo_1.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/HDA_SimulationSail_10340_6898_0_main_geo_1.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Houdini/Bake/Sail/HDA_SimulationSail_10340_6898_0_main_geo_2.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/HDA_SimulationSail_10340_6898_0_main_geo_2.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Houdini/Bake/Sail/HDA_SimulationSail_10340_6898_0_main_geo_3.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/HDA_SimulationSail_10340_6898_0_main_geo_3.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Houdini/Bake/Sail/HDA_SimulationSail_3_10_0_main_geo.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/HDA_SimulationSail_3_10_0_main_geo.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Houdini/Bake/Sail/HDA_SimulationSail_3_10_0_main_geo_1.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/HDA_SimulationSail_3_10_0_main_geo_1.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Houdini/Bake/Sail/HDA_SimulationSail_3_10_0_main_geo_2.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/HDA_SimulationSail_3_10_0_main_geo_2.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Houdini/Bake/Sail/HDA_SimulationSail_6891_6898_0_main_geo.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/HDA_SimulationSail_6891_6898_0_main_geo.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/HoudiniEngine/Bake/HDA_SimulationSail_5_16_0_main_geo_1.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/HDA_SimulationSail_5_16_0_main_geo_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/KB3D/KB3D_MedievalMarketplace/Geometries/KB3D_MED_BldgLG_E_Workshop.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/KB3D_MED_BldgLG_E_Workshop.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Landscape_vol_02/meshes/exterior_props/SM_sack_b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_sack_b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Landscape_vol_02/meshes/exterior_props/SM_sack_c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_sack_c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Landscape_vol_02/meshes/utensils/SM_bottle_a.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_bottle_a.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Landscape_vol_02/meshes/utensils/SM_bottle_b.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_bottle_b.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Landscape_vol_02/meshes/utensils/SM_bottle_c.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_bottle_c.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Landscape_vol_02/meshes/utensils/SM_bottle_d.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_bottle_d.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Landscape_vol_02/meshes/utensils/SM_bottle_f.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_bottle_f.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Landscape_vol_02/meshes/utensils/SM_bottle_g.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_bottle_g.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Landscape_vol_02/meshes/utensils/SM_bottle_h.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_bottle_h.model", MODEL::NONANIM);

    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/LevelArtToolbox/Clouds/Sky_Card/Meshes/Cloud_Mesh.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/Cloud_Mesh.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/LevelTools/InvisibleWalls/SM_InvisibleWalls.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_InvisibleWalls.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Ball_And_Chain.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Ball_And_Chain.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Bed.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bed.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Candle_Holder.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Candle_Holder.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_CandleHolder_Bronze.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_CandleHolder_Bronze.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_CandleHolder_Iron.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_CandleHolder_Iron.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_CandleStick_Iron.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_CandleStick_Iron.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Lock_Open.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Lock_Open.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Pot_A_Body.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pot_A_Body.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Pot_A_Complete.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pot_A_Complete.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Pot_A_Lid.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pot_A_Lid.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Pot_B_Body.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pot_B_Body.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Pot_B_Complete.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pot_B_Complete.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Pot_C_Body.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pot_C_Body.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Pot_C_Complete.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pot_C_Complete.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Statue_Hooded_Metal.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Statue_Hooded_Metal.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/MedievalDungeon/Meshes/Props/SM_Table.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Table.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Barrel_On_Stand_udmmfbpqx/Barrel_On_Stand_LOD0_udmmfbpqx.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Barrel_On_Stand_LOD0_udmmfbpqx.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Beach_Boulder_ukopebls/S_Beach_Boulder_ukopebls_lod0_Var1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Beach_Boulder_ukopebls_lod0_Var1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Blacksmith_Anvil_uckoci3fa/Blacksmith_Anvil_LOD0_uckoci3fa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Blacksmith_Anvil_LOD0_uckoci3fa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Blacksmith_Tongs_udmjddsqx/Blacksmith_Tongs_LOD0_udmjddsqx.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Blacksmith_Tongs_LOD0_udmjddsqx.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Broken_Wooden_Wheel_ucsoecjfa/Broken_Wooden_Wheel_LOD0_ucsoecjfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Broken_Wooden_Wheel_LOD0_ucsoecjfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Bundled_Rope_Coil_vhnmbdcs/Bundled_Rope_Coil_LOD0_vhnmbdcs.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Bundled_Rope_Coil_LOD0_vhnmbdcs.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Bundled_Rope_Coils_vhnmee2s/Bundled_Rope_Coils_LOD0_vhnmee2s.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Bundled_Rope_Coils_LOD0_vhnmee2s.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Candle_Holder_uehmah1hw/Candle_Holder_LOD0_uehmah1hw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Candle_Holder_LOD0_uehmah1hw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Castle_Floor_Stone_sgyvB/Castle_Floor_Stone_LOD0_sgyvB.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Castle_Floor_Stone_LOD0_sgyvB.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Clay_Toy_Bear_ugikfczhw/Clay_Toy_Bear_LOD0_ugikfczhw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Clay_Toy_Bear_LOD0_ugikfczhw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Concrete_Rubble_Pile_tfxteboda/S_Concrete_Rubble_Pile_tfxteboda_lod0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Concrete_Rubble_Pile_tfxteboda_lod0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Damaged_Picture_Frame_ukpidjpaw/Damaged_Picture_Frame_LOD0_ukpidjpaw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Damaged_Picture_Frame_LOD0_ukpidjpaw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Decorative_Clay_Pot_uepjde0va/Decorative_Clay_Pot_LOD0_uepjde0va.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Decorative_Clay_Pot_LOD0_uepjde0va.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Decorative_Picture_Frame_ukkocfnbw/Decorative_Picture_Frame_LOD0_ukkocfnbw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Decorative_Picture_Frame_LOD0_ukkocfnbw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Decorative_Picture_Frame_ukkpdhqbw/Decorative_Picture_Frame_LOD0_ukkpdhqbw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Decorative_Picture_Frame_LOD0_ukkpdhqbw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Decorative_Statue_Pillar_vd4ibgcva/Decorative_Statue_Pillar_LOD0_vd4ibgcva.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Decorative_Statue_Pillar_LOD0_vd4ibgcva.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Decorative_Stone_Relief_Moulding_umquebefa/Decorative_Stone_Relief_Moulding_LOD0_umquebefa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Decorative_Stone_Relief_Moulding_LOD0_umquebefa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Decorative_Stone_Relief_Sculpture_umkmaahfa/Decorative_Stone_Relief_Sculpture_LOD0_umkmaahfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Decorative_Stone_Relief_Sculpture_LOD0_umkmaahfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Dirty_Wooden_Table_tl1xfcbfa/Dirty_Wooden_Table_LOD0_tl1xfcbfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Dirty_Wooden_Table_LOD0_tl1xfcbfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Flower_Pot_tlulehkva/Flower_Pot_LOD0_tlulehkva.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Flower_Pot_LOD0_tlulehkva.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Flower_Pot_tmckfishw/Flower_Pot_LOD0_tmckfishw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Flower_Pot_LOD0_tmckfishw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Flower_Pot_tmekfduiw/Flower_Pot_LOD0_tmekfduiw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Flower_Pot_LOD0_tmekfduiw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Forest_Roots_ti1lejbfa/Forest_Roots_LOD0_ti1lejbfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Forest_Roots_LOD0_ti1lejbfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Huge_Nordic_Coastal_Cliff_ulkiejkva/Huge_Nordic_Coastal_Cliff_LOD0_ulkiejkva.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Huge_Nordic_Coastal_Cliff_LOD0_ulkiejkva.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Japanese_Decorative_Lantern_veplchiqx/Japanese_Decorative_Lantern_LOD0_veplchiqx.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Japanese_Decorative_Lantern_LOD0_veplchiqx.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Japanese_Park_Stairs_veqhch1/Japanese_Park_Stairs_LOD0_veqhch1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Japanese_Park_Stairs_LOD0_veqhch1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Japanese_Park_Stairs_veugccy/Japanese_Park_Stairs_LOD0_veugccy.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Japanese_Park_Stairs_LOD0_veugccy.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Japanese_Shrine_Stairs_ud4mbgtfa_3d/Japanese_Shrine_Stairs_LOD0_ud4mbgtfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Japanese_Shrine_Stairs_LOD0_ud4mbgtfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Jute_Jug_ueihbhefa/Jute_Jug_LOD0_ueihbhefa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Jute_Jug_LOD0_ueihbhefa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Limestone_Rocks_ub5tabnda/Limestone_Rocks_LOD0_ub5tabnda.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Limestone_Rocks_LOD0_ub5tabnda.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Limestone_Rocks_ubordbyda/Limestone_Rocks_LOD0_ubordbyda.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Limestone_Rocks_LOD0_ubordbyda.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Links_and_Modular_Chain_uc1uegjhx/Links_And_Modular_Chain_LOD0_uc1uegjhx_1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Links_And_Modular_Chain_LOD0_uc1uegjhx_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Links_and_Modular_Chain_uc1uegjhx/Links_And_Modular_Chain_LOD0_uc1uegjhx_13.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Links_And_Modular_Chain_LOD0_uc1uegjhx_13.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Massive_Nordic_Coastal_Cliff_vdssailfa/S_Massive_Nordic_Coastal_Cliff_vdssailfa_lod0_Var1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Massive_Nordic_Coastal_Cliff_vdssailfa_lod0_Var1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Massive_Nordic_Coastal_Cliff_ve3hahfcb/Massive_Nordic_Coastal_Cliff_LOD0_ve3hahfcb_Higher.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Massive_Nordic_Coastal_Cliff_LOD0_ve3hahfcb_Higher.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Massive_Nordic_Coastal_Cliff_vefkehbva_3d/Massive_Nordic_Coastal_Cliff_LOD0_vefkehbva.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Massive_Nordic_Coastal_Cliff_LOD0_vefkehbva.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Massive_Nordic_Coastal_Cliff_venrdcgga/Massive_Nordic_Coastal_Cliff_LOD0_venrdcgga.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Massive_Nordic_Coastal_Cliff_LOD0_venrdcgga.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Massive_Nordic_Coastal_Cliff_veqnci0db/Massive_Nordic_Coastal_Cliff_LOD0_veqnci0db.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Massive_Nordic_Coastal_Cliff_LOD0_veqnci0db.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Massive_Nordic_Coastal_Cliff_vffjfgeqx/Massive_Nordic_Coastal_Cliff_LOD0_vffjfgeqx_3.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Massive_Nordic_Coastal_Cliff_LOD0_vffjfgeqx_3.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Massive_Nordic_Coastal_Cliff_vfmjadufa/Massive_Nordic_Coastal_Cliff_LOD0_vfmjadufa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Massive_Nordic_Coastal_Cliff_LOD0_vfmjadufa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Massive_Tundra_Rock_Formation_wd4hffaqx/S_Massive_Tundra_Rock_Formation_wd4hffaqx_lod3_Var1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Massive_Tundra_Rock_Formation_wd4hffaqx_lod3_Var1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Massive_Tundra_Rock_Formation_wdysbfoga/S_Massive_Tundra_Rock_Formation_wdysbfoga_lod3_Var1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Massive_Tundra_Rock_Formation_wdysbfoga_lod3_Var1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Metal_Pot_vfyqcj2ga/Metal_Pot_LOD0_vfyqcj2ga_1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Metal_Pot_LOD0_vfyqcj2ga_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Modular_Chained_Bollard_ujwrffrdw_01/Modular_Chained_Bollard_LOD0_ujwrffrdw_1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Modular_Chained_Bollard_LOD0_ujwrffrdw_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Modular_Chained_Bollard_ujwrffrdw_01/Modular_Chained_Bollard_LOD0_ujwrffrdw_2.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Modular_Chained_Bollard_LOD0_ujwrffrdw_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Modular_Handrail_End_Posts_Kit_00/uifnagldw_LOD0_1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/uifnagldw_LOD0_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Modular_Pillar_wmbofcqdw/S_Modular_Pillar_wmbofcqdw_lod0_Var3_Broken.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Modular_Pillar_wmbofcqdw_lod0_Var3_Broken.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Mossy_Embankment_th0achsda/S_Mossy_Embankment_th0achsda_lod0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Mossy_Embankment_th0achsda_lod0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Nordic_Beach_Rock_00/uk3lcj2ga_LOD0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/uk3lcj2ga_LOD0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Nordic_Beach_Rock_Formation_uktkfdg/Nordic_Beach_Rock_Formation_LOD0_uktkfdg.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Nordic_Beach_Rock_Formation_LOD0_uktkfdg.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Nordic_Beach_Rock_Formation_vkujfekfa/Nordic_Beach_Rock_Formation_LOD0_vkujfekfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Nordic_Beach_Rock_Formation_LOD0_vkujfekfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Nordic_Beach_Rocks_vbokechga/S_Nordic_Beach_Rocks_vbokechga_lod0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Nordic_Beach_Rocks_vbokechga_lod0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Nordic_Coastal_Cliff_ulejebpfa/Nordic_Coastal_Cliff_LOD0_ulejebpfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Nordic_Coastal_Cliff_LOD0_ulejebpfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Nordic_Coastal_Cliff_ullqbb1ga/Nordic_Coastal_Cliff_LOD0_ullqbb1ga.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Nordic_Coastal_Cliff_LOD0_ullqbb1ga.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Nordic_Coastal_Cliff_ulmiccava_3d/Nordic_Coastal_Cliff_LOD0_ulmiccava.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Nordic_Coastal_Cliff_LOD0_ulmiccava.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Nordic_Coastal_Cliff_vi5lcjpfa/Nordic_Coastal_Cliff_LOD0_vi5lcjpfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Nordic_Coastal_Cliff_LOD0_vi5lcjpfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/null_vdjlainaa/Props_Books_LOD0_vdjlainaa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Props_Books_LOD0_vdjlainaa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/null_vkskfjscb/Historical_Medieval_LOD0_vkskfjscb.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Historical_Medieval_LOD0_vkskfjscb.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Alembic_uckmfagfa_00/Old_Alembic_LOD0_uckmfagfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Alembic_LOD0_uckmfagfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Bellows_ugchfgdga/Old_Bellows_LOD0_ugchfgdga.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Bellows_LOD0_ugchfgdga.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Candle_Holder_uczpbdxfa/Old_Candle_Holder_LOD0_uczpbdxfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Candle_Holder_LOD0_uczpbdxfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Carafe_ucuqbhgfa/Old_Carafe_LOD0_ucuqbhgfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Carafe_LOD0_ucuqbhgfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Clay_Pitcher_tl1tbhnfa/Old_Clay_Pitcher_LOD0_tl1tbhnfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Clay_Pitcher_LOD0_tl1tbhnfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Cushion_vishcehdb/Old_Cushion_LOD0_vishcehdb.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Cushion_LOD0_vishcehdb.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Cushion_vizmci3va/Old_Cushion_LOD0_vizmci3va.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Cushion_LOD0_vizmci3va.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Damaged_Book_vf1fddhiw/Old_Damaged_Book_LOD0_vf1fddhiw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Damaged_Book_LOD0_vf1fddhiw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Jar_uc1qbddqx/Old_Jar_LOD0_uc1qbddqx.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Jar_LOD0_uc1qbddqx.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Metal_Jug_ubitbbifa/Old_Metal_Jug_LOD0_ubitbbifa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Metal_Jug_LOD0_ubitbbifa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Metal_Oil_Can_ukpifg1bw/Old_Metal_Oil_Can_LOD0_ukpifg1bw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Metal_Oil_Can_LOD0_ukpifg1bw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Metal_Pot_ubuneizfa/Old_Metal_Pot_LOD0_ubuneizfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Metal_Pot_LOD0_ubuneizfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Metal_Stool_ukknbeyaw_00/Old_Metal_Stool_LOD0_ukknbeyaw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Metal_Stool_LOD0_ukknbeyaw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Pitchfork_uhcjeeuga/S_Old_Pitchfork_uhcjeeuga_lod0_Var1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Old_Pitchfork_uhcjeeuga_lod0_Var1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Scythe_tmgqcb2fa/S_Old_Scythe_tmgqcb2fa_lod0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Old_Scythe_tmgqcb2fa_lod0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Stove_ueppbilga/Old_Stove_LOD0_ueppbilga.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Stove_LOD0_ueppbilga.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Well_Crank_ugcicbhga/Old_Well_Crank_LOD0_ugcicbhga.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Well_Crank_LOD0_ugcicbhga.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Wicker_Basket_ukqpfhsaw/Old_Wicker_Basket_LOD0_ukqpfhsaw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Wicker_Basket_LOD0_ukqpfhsaw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Wood_Boards_ricaS/Old_Wood_Boards_LOD0_ricaS_1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Wood_Boards_LOD0_ricaS_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Wood_Boards_ricaS/Old_Wood_Boards_LOD0_ricaS_2.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Wood_Boards_LOD0_ricaS_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Wood_Boards_ricaS/Old_Wood_Boards_LOD0_ricaS_3.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Wood_Boards_LOD0_ricaS_3.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Wood_Boards_ricaS/Old_Wood_Boards_LOD0_ricaS_4.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Wood_Boards_LOD0_ricaS_4.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Wood_Boards_ricaS/Old_Wood_Boards_LOD0_ricaS_5.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Wood_Boards_LOD0_ricaS_5.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Wooden_Bucket_tl3ifdmfa/Old_Wooden_Bucket_LOD0_tl3ifdmfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Wooden_Bucket_LOD0_tl3ifdmfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Wooden_Bucket_ubupeirfa/Old_Wooden_Bucket_LOD0_ubupeirfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Wooden_Bucket_LOD0_ubupeirfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Wooden_Carafe_udzjebtfa_00/Old_Wooden_Carafe_LOD0_udzjebtfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Wooden_Carafe_LOD0_udzjebtfa_00.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Wooden_Carafe_udzjebtfa/Old_Wooden_Carafe_LOD0_udzjebtfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Wooden_Carafe_LOD0_udzjebtfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Old_Wooden_Crate_ukqoeiwbw/Old_Wooden_Crate_LOD0_ukqoeiwbw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Old_Wooden_Crate_LOD0_ukqoeiwbw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Palisade_Spike_tjleffvfa/Palisade_Spike_LOD0_tjleffvfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Palisade_Spike_LOD0_tjleffvfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Palisade_Spike_tjlgagbfa_00/Palisade_Spike_LOD0_tjlgagbfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Palisade_Spike_LOD0_tjlgagbfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Palisade_Spike_tjribasfa/Palisade_Spike_LOD0_tjribasfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Palisade_Spike_LOD0_tjribasfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Pile_of_Chains_uc1ufamhx/Pile_Of_Chains_LOD0_uc1ufamhx.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Pile_Of_Chains_LOD0_uc1ufamhx.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Rope_Coil_vcsoddfs/Rope_Coil_LOD0_vcsoddfs.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Rope_Coil_LOD0_vcsoddfs.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Rusty_Bolt_tjuldjnjw/Rusty_Bolt_LOD0_tjuldjnjw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Rusty_Bolt_LOD0_tjuldjnjw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Rusty_Hanging_Chain_wcwsfhzdw/Rusty_Hanging_Chain_LOD0_wcwsfhzdw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Rusty_Hanging_Chain_LOD0_wcwsfhzdw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Rusty_Hanging_Chain_wcwsfihdw/Rusty_Hanging_Chain_LOD0_wcwsfihdw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Rusty_Hanging_Chain_LOD0_wcwsfihdw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Rusty_Metal_Milk_Churn_ukoschvbw/Rusty_Metal_Milk_Churn_LOD0_ukoschvbw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Rusty_Metal_Milk_Churn_LOD0_ukoschvbw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Rusty_Metal_Tub_ukqkecpbw/Rusty_Metal_Tub_LOD0_ukqkecpbw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Rusty_Metal_Tub_LOD0_ukqkecpbw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Sandbag_Pile_udqjbg1qx/Sandbag_Pile_LOD0_udqjbg1qx.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Sandbag_Pile_LOD0_udqjbg1qx.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Small_Clay_Jar_ubqtabsfa/Small_Clay_Jar_LOD0_ubqtabsfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Small_Clay_Jar_LOD0_ubqtabsfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Small_Wooden_Chest_ubqsdhdfa/Small_Wooden_Chest_LOD0_ubqsdhdfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Small_Wooden_Chest_LOD0_ubqsdhdfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Stained_Brown_Book_vf1fdaaiw_00/Stained_Brown_Book_LOD0_vf1fdaaiw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Stained_Brown_Book_LOD0_vf1fdaaiw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Tarped_Crate_vhtibbe/Tarped_Crate_LOD0_vhtibbe.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Tarped_Crate_LOD0_vhtibbe.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Tundra_Rock_vixsdi3dw/Tundra_Rock_LOD0_vixsdi3dw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Tundra_Rock_LOD0_vixsdi3dw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Vintage_Ceramic_Bowl_ugkkaeqjw/Vintage_Ceramic_Bowl_LOD0_ugkkaeqjw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Vintage_Ceramic_Bowl_LOD0_ugkkaeqjw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wall_Mounted_Chain_uiziegbdw_00/Wall_Mounted_Chain_LOD0_uiziegbdw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wall_Mounted_Chain_LOD0_uiziegbdw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Ammo_Crate_uddkcfgqx/Wooden_Ammo_Crate_LOD0_uddkcfgqx.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Ammo_Crate_LOD0_uddkcfgqx.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Ammo_Crate_udyrecgfa/Wooden_Ammo_Crate_LOD0_udyrecgfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Ammo_Crate_LOD0_udyrecgfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Ammo_Crate_uehqdivfa/Wooden_Ammo_Crate_LOD0_uehqdivfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Ammo_Crate_LOD0_uehqdivfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Barrel_00/uc2ichvqx_LOD0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/uc2ichvqx_LOD0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Barrel_01/tmgmfeefa_LOD0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/tmgmfeefa_LOD0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Barrel_tmgmfeefa/Wooden_Barrel_LOD0_tmgmfeefa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Barrel_LOD0_tmgmfeefa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Barrel_tmrveaeda/Wooden_Barrel_LOD0_tmrveaeda.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Barrel_LOD0_tmrveaeda.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Barrel_uc2ichvqx_00/Wooden_Barrel_LOD0_uc2ichvqx.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Barrel_LOD0_uc2ichvqx.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Barrel_udlmcdhqx/Wooden_Barrel_LOD0_udlmcdhqx.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Barrel_LOD0_udlmcdhqx.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Beam_00/uebpbd3fa_LOD0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/uebpbd3fa_LOD0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Beam_01/uebpbetfa_LOD0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/uebpbetfa_LOD0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Beam_02/uebpbhcfa_LOD0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/uebpbhcfa_LOD0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Beam_02/uebpbhcfa_LOD0_2.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/uebpbhcfa_LOD0_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_caddy_ukwteiiaw_00/Wooden_Caddy_LOD0_ukwteiiaw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Caddy_LOD0_ukwteiiaw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Chair_ukipagtbw/Wooden_Chair_LOD0_ukipagtbw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Chair_LOD0_ukipagtbw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Chair_uknqadhbw/Wooden_Chair_LOD0_uknqadhbw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Chair_LOD0_uknqadhbw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Chest_ulejaaxga/Wooden_Chest_LOD0_ulejaaxga.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Chest_LOD0_ulejaaxga.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Crate_ugzgagwga/Wooden_Crate_LOD0_ugzgagwga_Aset_container_box_M_ugzgagwga_00_LOD0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Crate_LOD0_ugzgagwga_Aset_container_box_M_ugzgagwga_00_LOD0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Crate_ulehaj3fa/Wooden_Crate_LOD0_ulehaj3fa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Crate_LOD0_ulehaj3fa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Floor_Lamp_vi5hbjgga/Wooden_Floor_Lamp_LOD0_vi5hbjgga_Aset_props__M_vi5hbjgga_00_LOD0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Floor_Lamp_LOD0_vi5hbjgga_Aset_props__M_vi5hbjgga_00_LOD0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Keg_ucurag3fa/Wooden_Keg_LOD0_ucurag3fa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Keg_LOD0_ucurag3fa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Ladder_ukimedmaw/Wooden_Ladder_LOD0_ukimedmaw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Ladder_LOD0_ukimedmaw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Music_Chair_ukmpbbsaw_00/Wooden_Music_Chair_LOD0_ukmpbbsaw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Music_Chair_LOD0_ukmpbbsaw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Music_Stand_ukmsfieaw/Wooden_Music_Stand_LOD0_ukmsfieaw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Music_Stand_LOD0_ukmsfieaw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Standing_Coat_Hanger_ukknbhgbw/Wooden_Standing_Coat_Hanger_LOD0_ukknbhgbw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Standing_Coat_Hanger_LOD0_ukknbhgbw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Stool_ucspai0fa/Wooden_Stool_LOD0_ucspai0fa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Stool_LOD0_ucspai0fa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Stool_ukmjfdkbw/Wooden_Stool_LOD0_ukmjfdkbw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Stool_LOD0_ukmjfdkbw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Table_uc1kebzfa_00/Wooden_Table_LOD0_uc1kebzfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Table_LOD0_uc1kebzfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Wheel_ueukbgzfa/Wooden_Wheel_LOD0_ueukbgzfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Wheel_LOD0_ueukbgzfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wooden_Wheelbarrow_tmruaaeda/Wooden_Wheelbarrow_LOD0_tmruaaeda.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wooden_Wheelbarrow_LOD0_tmruaaeda.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Worn_Violin_Case_ukphae2aw/Worn_Violin_Case_LOD0_ukphae2aw_1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Worn_Violin_Case_LOD0_ukphae2aw_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Worn_Wooden_Crate_vi5hdewga/Worn_Wooden_Crate_LOD0_vi5hdewga_Aset_props_storage_M_vi5hdewga_00_LOD0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Worn_Wooden_Crate_LOD0_vi5hdewga_Aset_props_storage_M_vi5hdewga_00_LOD0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Worn_Wooden_Crate_vi5hdewga/Worn_Wooden_Crate_LOD0_vi5hdewga_Aset_props_storage_M_vi5hdewga_01_LOD0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Worn_Wooden_Crate_LOD0_vi5hdewga_Aset_props_storage_M_vi5hdewga_01_LOD0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Worn_Wooden_Stool_ukoqdjfaw/Worn_Wooden_Stool_LOD0_ukoqdjfaw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Worn_Wooden_Stool_LOD0_ukoqdjfaw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wrinkled_Tarp_vhtidbb/Wrinkled_Tarp_LOD0_vhtidbb.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wrinkled_Tarp_LOD0_vhtidbb.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Assets/Wrinkled_Tarp_vieldbo/Wrinkled_Tarp_LOD0_vieldbo.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Wrinkled_Tarp_LOD0_vieldbo.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Plants/Sea_Thrift_vkbgaihha/S_Sea_Thrift_vkbgaihha_Var1_lod0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Sea_Thrift_vkbgaihha_Var1_lod0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Plants/Tundra_Grass_wk2oaeyqx/S_Tundra_Grass_wk2oaeyqx_Var22_lod0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Tundra_Grass_wk2oaeyqx_Var22_lod0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Plants/Tundra_Grass_wk2oaeyqx/S_Tundra_Grass_wk2oaeyqx_Var32_lod0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Tundra_Grass_wk2oaeyqx_Var32_lod0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Megascans/3D_Plants/Wild_Grass_vdilbaiia/S_Wild_Grass_vdilbaiia_Var10_lod0.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/S_Wild_Grass_vdilbaiia_Var10_lod0.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/Bell.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Bell.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/DeadGestrals/DeadGestral_1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/DeadGestral_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/DeadGestrals/DeadGestral_10.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/DeadGestral_10.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/DeadGestrals/DeadGestral_12.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/DeadGestral_12.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/DeadGestrals/DeadGestral_2.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/DeadGestral_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/DeadGestrals/DeadGestral_6.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/DeadGestral_6.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/DeadGestrals/DeadGestral_8.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/DeadGestral_8.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/GiantTotem.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/GiantTotem.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/Kite_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Kite_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/Kite_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Kite_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/Kite_C.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Kite_C.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/Mask_AA.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Mask_AA.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/Mask_BB.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Mask_BB.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/Mask_CC.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Mask_CC.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/Mask_DD.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Mask_DD.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/AncientSanctuary/Mask_EE.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Mask_EE.model", MODEL::NONANIM);

    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Basics/Cone_Nanite.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/Cone_Nanite.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Basics/Cube_Nanite.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/Cube_Nanite.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Basics/Cylinder_Nanite.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/Cylinder_Nanite.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Basics/SM_Octogone.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_Octogone.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Basics/Sphere_Nanite.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/Sphere_Nanite.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/CleasWorkshop/Frame1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Frame1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/CleasWorkshop/Frame2.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Frame2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/CleasWorkshop/Frame3.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Frame3.model", MODEL::NONANIM);

    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Common/FloattingRocks/SM_MERGED_GroupActor_111.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_MERGED_GroupActor_111.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Common/FloattingRocks/SM_MERGED_SM_SkyRocks_8.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_MERGED_SM_SkyRocks_8.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Common/SM_Letter_Alicia_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Letter_Alicia_01.model", MODEL::NONANIM);

    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Common/SM_SkyRocks_2.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_SkyRocks_2.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Common/SM_SkyRocks_3.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_SkyRocks_3.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Common/SM_SkyRocks_4.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_SkyRocks_4.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Common/SM_Stool_ParentTree_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Stool_ParentTree_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Common/SM_TreeLog_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_TreeLog_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Common/SM_TreeLog_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_TreeLog_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Destructibles/Props/Mirror/SM_Mirror_Wall_Destructible.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Mirror_Wall_Destructible.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Destructibles/Props/Paint/SM_Paint_BoulderBreak_Opti2.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Paint_BoulderBreak_Opti2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Destructibles/StaticMesh/SM_Barrel_A_Destructible.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrel_A_Destructible.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Destructibles/StaticMesh/SM_Barrel_B_Destructible.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrel_B_Destructible.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Destructibles/StaticMesh/SM_Barrel_C_Destructible.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Barrel_C_Destructible.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Destructibles/StaticMesh/SM_Crate_A_Var1_Destructible.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_A_Var1_Destructible.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Destructibles/StaticMesh/SM_Crate_A_Var2_Destructible.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_A_Var2_Destructible.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Destructibles/StaticMesh/SM_Crate_A_Var3_Destructible.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_A_Var3_Destructible.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Destructibles/StaticMesh/SM_Crate_B_Var1_Destructible.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_B_Var1_Destructible.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Destructibles/StaticMesh/SM_Crate_C_Var1_Destructible.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_C_Var1_Destructible.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Destructibles/StaticMesh/SM_Crate_C_Var2_Destructible.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_C_Var2_Destructible.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Destructibles/StaticMesh/SM_Crate_C_Var3_Destructible.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_C_Var3_Destructible.model", MODEL::NONANIM);

    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Env/LandscapeLowPoly/SM_Infil_Treecards_Cluster_01.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_Infil_Treecards_Cluster_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Foliage/Yellow_Forest/Old/SM_Heracleum_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Heracleum_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Cannon_Structure.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Cannon_Structure.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Cannon_Wheel.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Cannon_Wheel.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Corpses/ST_CorpseMale01_Sitting07_Base.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/ST_CorpseMale01_Sitting07_Base.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Elevator_PartA.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Elevator_PartA.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Lever_final.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Lever_final.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Ruins/SM_Pillar_A_transition.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pillar_A_transition.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Ruins/SM_Pillar_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pillar_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Ruins/SM_Pillar_B_Down.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pillar_B_Down.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Ruins/SM_Ruin_Brick_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Ruin_Brick_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Ruins/SM_Ruin_Brick_02.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Ruin_Brick_02.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Ruins/SM_Ruin_Brick_03.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Ruin_Brick_03.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Ruins/SM_Top_Column_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Top_Column_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/SM_Armband.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Armband.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/SM_BigCanon_Cart_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_BigCanon_Cart_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/SM_CastleStairs_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_CastleStairs_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Trebuchet_PartA.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Trebuchet_PartA.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralForest/PillarGF.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/PillarGF.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/Assets/Potato_1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Potato_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/Assets/Potato_2.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Potato_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/Assets/Potato_3.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Potato_3.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/Assets/Potato_4.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Potato_4.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/Bag_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Bag_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/Bed_Pot_Gestral_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Bed_Pot_Gestral_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/GolgraStatue.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/GolgraStatue.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/Lantern_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Lantern_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/NeonSign/NeonCardGame.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/NeonCardGame.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/Pancarte_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Pancarte_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/Pancarte_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Pancarte_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/Shoes_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Shoes_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/Shoes_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Shoes_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_GestralPillar01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_GestralPillar01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_GestralStructure01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_GestralStructure01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_GestralTunnel01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_GestralTunnel01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_GestralTunnel02.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_GestralTunnel02.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_GestralTunnel03.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_GestralTunnel03.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_GestralTunnel05.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_GestralTunnel05.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_GestralTunnel07.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_GestralTunnel07.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral02.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral02.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral03.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral03.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral04.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral04.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral05.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral05.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral06.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral06.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral07.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral07.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral08.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral08.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral09.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral09.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral10.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral10.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral14.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral14.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral19.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral19.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral20.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral20.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral21.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral21.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral22.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral22.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral23.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral23.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestral24.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestral24.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestralClosed02.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestralClosed02.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestralTwoStairs_001.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestralTwoStairs_001.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestralTwoStairs_002.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestralTwoStairs_002.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestralTwoStairs_003.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestralTwoStairs_003.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/SM_HouseGestralTwoStairs_004.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_HouseGestralTwoStairs_004.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GestralVillage/Vase_C.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Vase_C.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Anchor.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Anchor.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/HivePack/Formations_Set_A/Low_Rock_04.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Low_Rock_04.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/HivePack/Rocks_Set_A/Low_RockS_04.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Low_RockS_04.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_A_Medium.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_A_Medium.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_B_Medium.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_B_Medium.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_C_Medium.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_C_Medium.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_E_Medium.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_E_Medium.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_F_Medium.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_F_Medium.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_G_Medium.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_G_Medium.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_H_Medium.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_H_Medium.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_I_Medium.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_I_Medium.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_J_Medium.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_J_Medium.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_J_Medium_Broken_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_J_Medium_Broken_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_J_Medium_Broken_B_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_J_Medium_Broken_B_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_J_Medium_Broken_C_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_J_Medium_Broken_C_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_J_Medium_Broken_D_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_J_Medium_Broken_D_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Goblu/Rocks/SM_Rock_Goblu_K_Medium.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Goblu_K_Medium.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GPE/Grapple.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Grapple.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GPE/Grapple_Base.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Grapple_Base.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/GPE/SM_ClimbPoint_New_02.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_ClimbPoint_New_02.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Garden/SM_Flower_Leaf_Petal_C_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Flower_Leaf_Petal_C_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Garden/SM_Pile_Of_Petals_Big_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pile_Of_Petals_Big_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Garden/SM_Pile_Of_Petals_Mid_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pile_Of_Petals_Mid_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Garden/SM_Pile_Of_Petals_Small_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pile_Of_Petals_Small_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Modules/SM_Lumiere_Broken_Building_D_Part_B_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Lumiere_Broken_Building_D_Part_B_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Modules/SM_Lumiere_Broken_Building_Part_E_NoDoor_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Lumiere_Broken_Building_Part_E_NoDoor_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Modules/SM_Window_Barricade_01Flat.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Window_Barricade_01Flat.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Modules/SM_Window_Barricade_02Flat.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Window_Barricade_02Flat.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Modules/SM_Window_Barricade_03Flat.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Window_Barricade_03Flat.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/CobbeStoneBroken_Rework.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/CobbeStoneBroken_Rework.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/Flag_Cylinder.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Flag_Cylinder.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/Lumiere_Building_Debris_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Lumiere_Building_Debris_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Accordion_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Accordion_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Bench_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bench_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Bench_Solo_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bench_Solo_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Bin_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bin_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Bottle_Absinthe_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bottle_Absinthe_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Bottle_RedWine_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bottle_RedWine_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Bottle_Whiskey_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bottle_Whiskey_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Carousel_Horse_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Carousel_Horse_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_CentralPlazaFountain_Broken_B_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_CentralPlazaFountain_Broken_B_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Crate_BigBox_B_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_BigBox_B_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Crate_Broken_E_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Crate_Broken_E_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Direction_Sign_Pole_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Direction_Sign_Pole_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Fountain_Jacobins_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Fountain_Jacobins_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Guitar_Lune_v2_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Guitar_Lune_v2_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_NewsStand_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_NewsStand_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_RowingBoat_Motor_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_RowingBoat_Motor_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Sewer_Rubbles_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Sewer_Rubbles_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_StreetLamp_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_StreetLamp_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Lumiere/Props/SM_Winch_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Winch_01.model", MODEL::NONANIM);

    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Mannequin.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/Mannequin.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Bougeoir_A_LowB_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Bougeoir_A_LowB_UV.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Bougeoir_ArtDeco.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Bougeoir_ArtDeco.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Buste_B_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Buste_B_UV.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Carpet_fold.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Carpet_fold.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Ceiling_Light.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Ceiling_Light.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Chair_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Chair_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Clock.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Clock.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Clock_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Clock_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/CoffeeTable_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/CoffeeTable_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Console.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Console.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Fence_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Fence_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Floor_Angle.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Floor_Angle.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Floor_Giant_Pattern.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Floor_Giant_Pattern.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Lantern.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Lantern.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Main_Room_Floor.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Main_Room_Floor.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Manor_Portal_Low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Manor_Portal_Low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Molding_Square.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Molding_Square.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Pillar_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Pillar_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Rockingchair.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Rockingchair.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Altar_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Altar_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_ArmChair_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_ArmChair_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_ArtDeco_Chair.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_ArtDeco_Chair.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Ashtray.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Ashtray.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Balustrade_V2.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Balustrade_V2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_BarChair_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_BarChair_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_BathroomSink_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_BathroomSink_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Bell.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bell.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Bibelot_Coffret_Close_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bibelot_Coffret_Close_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Bibelot_Coffret_Open_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bibelot_Coffret_Open_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Bibelot_LittleFrame_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bibelot_LittleFrame_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Bibelot_Vase_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bibelot_Vase_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Bibelot_Vase_B_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bibelot_Vase_B_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Bibelot_Vase_C_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Bibelot_Vase_C_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Carpet_B_corner.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Carpet_B_corner.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Carpet_B_corner2.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Carpet_B_corner2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Carpet_B_middle.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Carpet_B_middle.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_FloorLamp_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_FloorLamp_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Globe_ArtDeco_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Globe_ArtDeco_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Kettle_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Kettle_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Mirror_Standing_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Mirror_Standing_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Mirror_Wall_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Mirror_Wall_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Pillar_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pillar_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Pot_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Pot_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Screen_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Screen_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_SideTable.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_SideTable.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_TableLamp_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_TableLamp_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Vase_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Vase_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Vase_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Vase_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Vintage_Cabinet.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Vintage_Cabinet.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/SM_Wardrobe_Mirror_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Wardrobe_Mirror_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Sofa_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Sofa_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Spinning_Wheel.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Spinning_Wheel.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Stairs_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Stairs_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Stairs_Pillar.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Stairs_Pillar.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Statue_A_Low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Statue_A_Low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Statue_B_Low_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Statue_B_Low_UV.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/Statue_Fountain_C_Low_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Statue_Fountain_C_Low_UV.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Manor/TableBasse_ArtDeco.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/TableBasse_ArtDeco.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks1/masks_low_Imask01_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/masks_low_Imask01_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks1/masks_low_Imask02_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/masks_low_Imask02_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks1/masks_low_Imask03_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/masks_low_Imask03_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks1/masks_low_Imask04_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/masks_low_Imask04_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks1/masks_low_Imask05_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/masks_low_Imask05_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks1/masks_low_Imask06_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/masks_low_Imask06_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks1/masks_low_Imask07_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/masks_low_Imask07_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks1/masks_low_Imask08_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/masks_low_Imask08_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks1/masks_low_Imask09_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/masks_low_Imask09_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks1/masks_low_Imask10_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/masks_low_Imask10_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks1/masks_low_Imask11_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/masks_low_Imask11_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks1/masks_low_Imask12_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/masks_low_Imask12_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks2/mask_part02_mask04_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/mask_part02_mask04_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks2/mask_part02_mask05_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/mask_part02_mask05_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks2/mask_part02_mask06_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/mask_part02_mask06_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks2/mask_part02_mask07_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/mask_part02_mask07_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks2/mask_part02_mask08_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/mask_part02_mask08_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks2/mask_part02_mask09_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/mask_part02_mask09_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks2/mask_part02_mask10_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/mask_part02_mask10_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks2/mask_part02_mask11_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/mask_part02_mask11_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks2/mask_part02_mask12_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/mask_part02_mask12_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks2/mask_part02_mask13_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/mask_part02_mask13_low.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Masks/Masks2/mask_part02_mask14_low.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/mask_part02_mask14_low.model", MODEL::NONANIM);

    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/MultiFaces/Cube/Cube_4x4x1.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/Cube_4x4x1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_BundleOfWood_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_BundleOfWood_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_Gear_Set_01i_NEW.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Gear_Set_01i_NEW.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_PlanksFloor01_NEW_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_PlanksFloor01_NEW_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_PlanksFloor02_NEW_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_PlanksFloor02_NEW_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_RicherBridge_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_RicherBridge_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_Scaffold_Rope.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Scaffold_Rope.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_Scaffold_Wood_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Scaffold_Wood_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_Scaffold_Wood_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Scaffold_Wood_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_Scaffold_Wood_C.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Scaffold_Wood_C.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_Tarps_H.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Tarps_H.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_Tarps_I.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Tarps_I.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_Wheel_D_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Wheel_D_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Reacher/SM_WoodenRusticBridge_Big_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_WoodenRusticBridge_Big_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Broken_Rock_Debris_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Broken_Rock_Debris_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Broken_Rock_Debris_B_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Broken_Rock_Debris_B_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_Medium_E.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_Medium_E.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_uk3nceuva.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_uk3nceuva.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_uk3ndfyga.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_uk3ndfyga.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_ukniffg.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_ukniffg.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_ukolajj.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_ukolajj.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_ukopbc2.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_ukopbc2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_uktkfdg.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_uktkfdg.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_ukxmdhuga.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_ukxmdhuga.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_ulejebpfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_ulejebpfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_ulkiejkva.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_ulkiejkva.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_ullqbb1ga.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_ullqbb1ga.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_ulujfanga.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_ulujfanga.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_ulznddxva.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_ulznddxva.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_vbwrfhhga.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_vbwrfhhga.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_vd4iecjva.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_vd4iecjva.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_veflbabqx.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_veflbabqx.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_vflrejtfa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_vflrejtfa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Rocks/SM_Rock_vixsdi3dw.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Rock_vixsdi3dw.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Seacliff/Lamps/SM_Lantern_SeaCliff_Clip_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Lantern_SeaCliff_Clip_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Siren/SM_Brasier_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Brasier_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Siren/SM_Censer_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Censer_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Siren/SM_Censer_A_NoChain_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Censer_A_NoChain_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Siren/SM_Censer_B_NoChain_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Censer_B_NoChain_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Siren/SM_Censer_C_NoChain_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Censer_C_NoChain_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Siren/SM_GroundModule_Jellyfish_Fabric_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_GroundModule_Jellyfish_Fabric_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Siren/SM_Urn_A_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Urn_A_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Siren/SM_Urn_C_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Urn_C_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/SM_MERGED_StaticMeshActor_846.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_MERGED_StaticMeshActor_846.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/SM_MERGED_StaticMeshActor_UAID_18C04D921BCF710E01_1342982915.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_MERGED_StaticMeshActor_UAID_18C04D921BCF710E01_1342982915.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Statues/Muse_Low_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Muse_Low_UV.model", MODEL::NONANIM);

    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Test/SM_TotemMiddle.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_TotemMiddle.model", MODEL::NONANIM);
    
    /* LOD 없으면 너무 무거움 */
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Trees/SpringMeadowTrees/SpringMeadowBush/SpringMeadowBush_2.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SpringMeadowBush_2.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/DO_NOT_USE_01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/DO_NOT_USE_01.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/Pillar_1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Pillar_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/Pillar_2_LowB_02.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Pillar_2_LowB_02.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/Props_A_Low_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Props_A_Low_UV.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/Props_C_Low_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Props_C_Low_UV.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/Props_H_Low_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Props_H_Low_UV.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/SM_Amber_pillar_double.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Amber_pillar_double.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/SM_Amber_pillar_Small_1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Amber_pillar_Small_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/SM_Amber_pillar_tall_1.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Amber_pillar_tall_1.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/SM_Amber_sap_pile_Nanite.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Amber_sap_pile_Nanite.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/SM_Amber_sap_Translucent.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Amber_sap_Translucent.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/SM_Jar_Head.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Jar_Head.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/SM_Sofa.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Sofa.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/Tent_A.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Tent_A.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/Tent_B.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/Tent_B.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/TreeTrunk_A_Low_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/TreeTrunk_A_Low_UV.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/TreeTrunk_B_Low_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/TreeTrunk_B_Low_UV.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/TreeTrunk_C_Low_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/TreeTrunk_C_Low_UV.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/TreeTrunk_D_Low_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/TreeTrunk_D_Low_UV.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/Yellow_Forest/TreeTrunk_E_Low_UV.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/TreeTrunk_E_Low_UV.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/SkyboxPack_III/Meshes/SM_Skybox_Mesh.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_Skybox_Mesh.model", MODEL::NONANIM);

    ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/SteamPunkEnvironment01/Meshes/SM_SPCoatHanger01_Mesh01.fbx",
        "Bin/Resources/Data/Gestral/Enviroments/SM_SPCoatHanger01_Mesh01.model", MODEL::NONANIM);

    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Textures/VAT/ArmBand/01/VAT_ArmBand1/geo/vertex_animation_textures2_mesh.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/vertex_animation_textures2_mesh.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Textures/VAT/ArmBand/02/VAT_ArmBand2/geo/vertex_animation_textures3_mesh.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/vertex_animation_textures3_mesh.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Textures/VAT/ArmBand/03/VAT_ArmBand3/geo/vertex_animation_textures4_mesh.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/vertex_animation_textures4_mesh.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Textures/VAT/ArmBand/04/VAT_ArmBand4/geo/vertex_animation_textures5_mesh.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/vertex_animation_textures5_mesh.model", MODEL::NONANIM);
    //
    //ModelConverter.Convert_Model("Bin/Resources/Models/Gestral/Sandfall/Content/Textures/VAT/Flag/geo/SM_Flag_VAT_001.fbx",
    //    "Bin/Resources/Data/Gestral/Enviroments/SM_Flag_VAT_001.model", MODEL::NONANIM);

#pragma endregion

#pragma region GESTRAL_CHARACTERS_ANIM   /* 35개 */
    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Attack_A.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Attack_A.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Attack_B.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Attack_B.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Attack_C.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Attack_C.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Attack_C_Montage.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Attack_C_Montage.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Dash_Backward.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Dash_Backward.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Dash_Backward_Montage.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Dash_Backward_Montage.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Death.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Death.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Hit_1.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Hit_1.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Hit_2.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Hit_2.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Hit_3.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Hit_3.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Idle.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Idle.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Run.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Run.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Run_Montage.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Run_Montage.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Run_Montage_SEQ1.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Run_Montage_SEQ1.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/BagPack_Walk.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/BagPack_Walk.anim");

    /* 뼈대 : SK_GestralMerchant_Backpack */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Backpack/Animations/Glaise_Dash_Backward_Montage1.fbx",
        "Bin/Resources/Data/Gestral/Characters/Backpack/Glaise_Dash_Backward_Montage1.anim");

    /* 뼈대 : SK_Golgra */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Golgra/Animations/Golgra_DashIn.fbx",
        "Bin/Resources/Data/Gestral/Characters/Golgra/Golgra_DashIn.anim");

    /* 뼈대 : SK_Golgra */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Golgra/Animations/Idles_Golgra.fbx",
        "Bin/Resources/Data/Gestral/Characters/Golgra/Idles_Golgra.anim");

    /* 뼈대 : SK_Golgra */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Golgra/Animations/Idles_Golgra_Counter.fbx",
        "Bin/Resources/Data/Gestral/Characters/Golgra/Idles_Golgra_Counter.anim");

    /* 뼈대 : SK_Golgra */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Golgra/Animations/Idles_Golgra_Stun.fbx",
        "Bin/Resources/Data/Gestral/Characters/Golgra/Idles_Golgra_Stun.anim");

    /* 뼈대 : SK_Golgra */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Golgra/Animations/Idles_Golgra_V2.fbx",
        "Bin/Resources/Data/Gestral/Characters/Golgra/Idles_Golgra_V2.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AM_Mime_Dash_In.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AM_Mime_Dash_In.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AM_Mime_Dash_Out.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AM_Mime_Dash_Out.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AS_Mime_Dash_In.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AS_Mime_Dash_In.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AS_Mime_Dash_Out.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AS_Mime_Dash_Out.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AS_Mime_Dead.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AS_Mime_Dead.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AS_Mime_Idle01_Loop.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AS_Mime_Idle01_Loop.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AS_Mime_Idle01_Loop_IsCountered.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AS_Mime_Idle01_Loop_IsCountered.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AS_Mime_Idle02.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AS_Mime_Idle02.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AS_Mime_Run.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AS_Mime_Run.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AS_Mime_Skill01.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AS_Mime_Skill01.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AS_Mime_Skill02.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AS_Mime_Skill02.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AS_Mime_Skill03.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AS_Mime_Skill03.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AS_Mime_Skill04.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AS_Mime_Skill04.anim");

    /* 뼈대 : SKM_Mime */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Gestrals/Mime/Anims/AS_Mime_Walk.fbx",
        "Bin/Resources/Data/Gestral/Characters/Mime/AS_Mime_Walk.anim");

#pragma endregion

#pragma region GESTRAL_NPCS_ANIM   /* 63개 */
    /* 뼈대 : SK_Gestral_Baby_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/A_Idle_BabyGestralPirateCaptain_B_02_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_Idle_BabyGestralPirateCaptain_B_02_UE5.anim");

    /* 뼈대 : SK_Gestral_Sumo_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/A_Idle_FatGestralsHappyDance_C_02_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_Idle_FatGestralsHappyDance_C_02_UE5.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/A_Idle_FloatingFaceDownInWater_A_02_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_Idle_FloatingFaceDownInWater_A_02_UE5.anim");

    /* 뼈대 : SK_Gestral_Baby_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/A_Idle_Seesaw_BabyGestral_02_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_Idle_Seesaw_BabyGestral_02_UE5.anim");

    /* 뼈대 : SK_Gestral_Sumo_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/A_Idle_Seesaw_FatGestral_02_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_Idle_Seesaw_FatGestral_02_UE5.anim");

    /* 뼈대 : SK_Gestral_Buff_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/A_Idle_Seesaw_StrongGestral_02_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_Idle_Seesaw_StrongGestral_02_UE5.anim");

    /* 뼈대 : SK_Gestral_Skinny_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/A_Idle_SkinnyGestralSittingInWater_02_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_Idle_SkinnyGestralSittingInWater_02_UE5.anim");

    /* 뼈대 : SK_Gestral_Tall_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/A_Idle_TallGestralSittingInWater_02_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_Idle_TallGestralSittingInWater_02_UE5.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/A_Idle_WaitingInLine_A_02_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_Idle_WaitingInLine_A_02_UE5.anim");

    /* 뼈대 : SK_Gestral_Baby_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/A_Idle_WaitingInLine_B_02_UE5_Baby.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_Idle_WaitingInLine_B_02_UE5_Baby.anim");

    /* 뼈대 : SK_Gestral_Buff_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/A_Idle_WaitingInLine_B_02_UE5_Strong.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_Idle_WaitingInLine_B_02_UE5_Strong.anim");

    /* 뼈대 : SK_Gestral_Skinny_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/Anim_Gestral_Skinny_Sitting.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Anim_Gestral_Skinny_Sitting.anim");

    /* 뼈대 : SK_Gestral_Sumo_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/Anim_Gestral_Sumo.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Anim_Gestral_Sumo.anim");

    /* 뼈대 : SK_Gestral_Tall_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/Anim_Gestral_Tall_SacredRiver.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Anim_Gestral_Tall_SacredRiver.anim");

    /* 뼈대 : SK_Gestral_Tall_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/Anim_Gestral_Tall_SacredRiver_IdleLoop.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Anim_Gestral_Tall_SacredRiver_IdleLoop.anim");

    /* 뼈대 : SK_Gestral_Tall_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/Anim_Gestral_Tall_SacredRiver_NocoResurrection.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Anim_Gestral_Tall_SacredRiver_NocoResurrection.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/Anim_NPC_Gestral_LeanWall.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Anim_NPC_Gestral_LeanWall.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/Anim_NPC_Gestral_LieDown1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Anim_NPC_Gestral_LieDown1.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/Anim_NPC_Gestral_SitChair.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Anim_NPC_Gestral_SitChair.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/AnimNPC_Gestral_LyingDown_Breathing.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/AnimNPC_Gestral_LyingDown_Breathing.anim");

    /* 뼈대 : SK_Gestral_Baby_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/AnimNPC_Gestral_Small_GrowupIdle.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/AnimNPC_Gestral_Small_GrowupIdle.anim");

    /* 뼈대 : SK_Noco */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/AnimNPC_Noco_NodYes.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/AnimNPC_Noco_NodYes.anim");

    /* 뼈대 : SK_Gestral_Buff_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/BuffGestralSitting.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/BuffGestralSitting.anim");

    /* 뼈대 : SK_Gestral_Buff_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/BuffGestralSittingInWater.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/BuffGestralSittingInWater.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/Gestral_GuitarIdle.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Gestral_GuitarIdle.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/GestralCheering_New.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralCheering_New.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/GestralFighting_1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralFighting_1.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/GestralFighting_2.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralFighting_2.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/GestralFighting_4.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralFighting_4.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/GestralFlexingMuscles.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralFlexingMuscles.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/GestralKneeling1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralKneeling1.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/GestralLookingDown.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralLookingDown.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/GestralLookingDown2.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralLookingDown2.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/GestralSittingAndTalkingOnTheFountain_A.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralSittingAndTalkingOnTheFountain_A.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/GestralSittingAndTalkingOnTheFountain_B.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralSittingAndTalkingOnTheFountain_B.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/GestralSittingInWater.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralSittingInWater.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/GestralSittingOnTheFountain1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralSittingOnTheFountain1.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/InjuredGestral.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/InjuredGestral.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/SittingGestral1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/SittingGestral1.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/SittingGestral3.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/SittingGestral3.anim");

    /* 뼈대 : SK_Gestral_Tall_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimNPC/Gestral/TallGestralSitting.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/TallGestralSitting.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimPacks/Boxer/idle01.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/idle01.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimPacks/Boxer/idle02.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/idle02.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimPacks/Idles/MC_Idles_Pack/ArmsCrossed/Pack_MCIdlesPack_am_ArmsCrossed_Idle_01_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Pack_MCIdlesPack_am_ArmsCrossed_Idle_01_UE5.anim");

    /* 뼈대 : SK_Gestral_Skinny_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimPacks/Idles/MC_Idles_Pack/ArmsCrossed/Pack_MCIdlesPack_am_ArmsCrossed_Idle_06_LookAround_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Pack_MCIdlesPack_am_ArmsCrossed_Idle_06_LookAround_UE5.anim");

    /* 뼈대 : SK_Gestral_Tall_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimPacks/Idles/MC_Idles_Pack/Shift/Pack_MCIdlesPack_am_Stand_Idle_ShiftL_Loop_01_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Pack_MCIdlesPack_am_Stand_Idle_ShiftL_Loop_01_UE5.anim");

    /* 뼈대 : SK_Gestral_Sumo_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/AnimPacks/Movement_AnimSetPro/SitChairLoop_UE5.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/SitChairLoop_UE5.anim");

    /* 뼈대 : SK_Gestral_Tall_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/NPC_Crowd/A_NPC_Back_on_wall_Variation_1.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_NPC_Back_on_wall_Variation_1.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Animations/NPC_Crowd/A_NPC_Standing_Armscrossed.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/A_NPC_Standing_Armscrossed.anim");

    /* 뼈대 : SK_Gestral_Baby_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/Gestrals/Animations/Baby/MM_Idle_Countered_Gestrals.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/MM_Idle_Countered_Gestrals.anim");

    /* 뼈대 : SK_Gestral_Sumo_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/Gestrals/Animations/Sumo/PotatoBag_Ranger_Skill3_EstocNinja_Variation.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/PotatoBag_Ranger_Skill3_EstocNinja_Variation.anim");

    /* 뼈대 : SK_Gestral_Tall_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/Enemies/Gestrals/Animations/Tall/GestralTall_Idle.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/GestralTall_Idle.anim");

    /* 뼈대 : SK_Gestral_Baby_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Animations/Animation_Baby_Gestral_Idle_World.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Animation_Baby_Gestral_Idle_World.anim");

    /* 뼈대 : SK_Gestral_Baby_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Animations/Animation_Baby_Gestral_Idle_World_2.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Animation_Baby_Gestral_Idle_World_2.anim");

    /* 뼈대 : SK_Gestral_Baby_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Animations/Animation_Baby_Gestral_Idle_World_3.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Animation_Baby_Gestral_Idle_World_3.anim");

    /* 뼈대 : SK_Gestral_Buff_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Animations/Animation_Buff_Gestral_Idle_World.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Animation_Buff_Gestral_Idle_World.anim");

    /* 뼈대 : SK_Gestral_Buff_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Animations/Animation_Buff_Gestral_Idle_World_2.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Animation_Buff_Gestral_Idle_World_2.anim");

    /* 뼈대 : SK_Gestral_Buff_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Animations/Animation_Buff_Gestral_LookingDown.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Animation_Buff_Gestral_LookingDown.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Animations/Animation_Chad_Gestral_Idle_World.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Animation_Chad_Gestral_Idle_World.anim");

    /* 뼈대 : SK_Gestral_Skinny_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Animations/Animation_Skinny_Gestral_Idle_World.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Animation_Skinny_Gestral_Idle_World.anim");

    /* 뼈대 : SK_Gestral_Sumo_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Animations/Animation_Sumo_Gestral_Idle_Battle.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Animation_Sumo_Gestral_Idle_Battle.anim");

    /* 뼈대 : SK_Gestral_Sumo_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Characters/NPCs/Animations/Animation_Sumo_Gestral_Idle_World.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Animation_Sumo_Gestral_Idle_World.anim");

    /* 뼈대 : SK_Gestral_Chad_UE5 */
    AnimConverter.Convert_Anim("Bin/Resources/Models/Gestral/Sandfall/Content/Meshes/ForgottenBattlefield/Corpses/Poses/Anim_Corpse_Laying_Pose3.fbx",
        "Bin/Resources/Data/Gestral/NPCs/Animations/Anim_Corpse_Laying_Pose3.anim");

#pragma endregion





//#pragma region TESTS_ANIM_MODEL
//    // 테스트용
//    ModelConverter.Convert_Model("Bin/Resources/Models/Fiona/Fiona.fbx",
//        "Bin/Resources/Data/Tests/Fiona.model", MODEL::ANIM);
//#pragma endregion
//
//#pragma region TESTS_NONANIM_MODEL
//    // 테스트용
//    ModelConverter.Convert_Model("Bin/Resources/Models/ForkLift/ForkLift.fbx",
//        "Bin/Resources/Data/Tests/ForkLift.model", MODEL::NONANIM,
//        XMMatrixScaling(0.01f, 0.01f, 0.01f) * XMMatrixRotationY(XMConvertToRadians(180.f)));
//#pragma endregion


    return 0;
}