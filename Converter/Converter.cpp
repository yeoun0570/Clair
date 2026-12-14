#include "Converter_Model.h"

int main()
{
    CConverter_Model    ModelConverter;

    ModelConverter.Convert_Model("Bin/Resources/Models/Characters/Verso/Outfits/Default.fbx",
                                 "Bin/Resources/Data/Characters/Verso/Outfits/Default.model");

    return 0;
}