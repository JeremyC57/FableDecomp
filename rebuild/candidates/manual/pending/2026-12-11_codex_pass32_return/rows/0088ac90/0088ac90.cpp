// Leaf: ?GFSaveSkeletalMorphTargetToFile@@YIXAAVCAFile@@ABVC3DSkeletalMorphTarget@@@Z
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30

#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_GFFLOATTOCHARSTRING
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/C3DSkeletalMorph.h"
#include "engine/fable_script_text.h"

void FABLE_FASTCALL GFSaveSkeletalMorphTargetToFile(CAFile& file, const C3DSkeletalMorphTarget& skeletal_morph_target)
{
    CCharString header("#Start_Bone_data\r\n", -1);
    header.SaveToFile(file);
    const CArray<C3DSkeletalBoneMorph>& morph_list = skeletal_morph_target.GetBoneMorphs();
    for (long c1 = 0; c1 < morph_list.size(); ++c1) {
        CCharString entry = morph_list[c1].GetName() + ": ";
        entry += GFFloatToCharString(morph_list[c1].GetScaling().X, 6) + ", ";
        entry += GFFloatToCharString(morph_list[c1].GetScaling().Y, 6) + ", ";
        entry += GFFloatToCharString(morph_list[c1].GetScaling().Z, 6) + ";\r\n";
        entry.SaveToFile(file);
    }
    header = "#End_bone_data\r\n";
    header.SaveToFile(file);
}
