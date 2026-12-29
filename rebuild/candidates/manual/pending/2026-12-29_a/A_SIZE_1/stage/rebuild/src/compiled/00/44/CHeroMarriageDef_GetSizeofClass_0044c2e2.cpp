// Leaf: ?GetSizeofClass@CHeroMarriageDef@@UAEKXZ
// Size mode: 0x0044C2E2 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CHEROMARRIAGEDEF_RTTI_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWIFE_MARRY
#include "engine/CHeroMarriageDef.h"
unsigned long CHeroMarriageDef::GetSizeofClass()
{
    return 0xC8;
}
// Flatten route (flatten_pilot v4, NF324): CHeroMarriageDef_GetSizeofClass -> CHeroMarriageDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CHeroMarriageDef.h opt-in FABLE_RETAIL_CTCWIFE_MARRY, FABLE_RETAIL_CHEROMARRIAGEDEF_RTTI_DECLS (preamble of CTCWife_ReceivedNiceGiftIsOpinionReactionHappening_006d0630.cpp).
