// Leaf: ?GetSizeofClass@CHeroExperienceDef@@UAEKXZ
// Size mode: 0x004EBA68 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_RTTI_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CHeroExperienceDef.h"
unsigned long CHeroExperienceDef::GetSizeofClass()
{
    return 180;
}
// Flatten route (flatten_pilot v4, NF324): CHeroExperienceDef_GetSizeofClass -> CHeroExperienceDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CHeroExperienceDef.h opt-in FABLE_RETAIL_CHEROEXPERIENCEDEF_RTTI_DECLS (preamble of CHeroExperienceDef_operator_004f914a.cpp).
