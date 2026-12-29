// Leaf: ?GetSizeofClass@CSkyDef@@UAEKXZ
// Size mode: 0x00455893 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSKYDEF_RTTI_DECLS
#include "engine/CSkyDef.h"
unsigned long CSkyDef::GetSizeofClass()
{
    return 0x80;
}
// Flatten route (flatten_pilot v4, NF324): CSkyDef_GetSizeofClass -> CSkyDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CSkyDef.h opt-in FABLE_RETAIL_DEF_CLASS_BASE, FABLE_RETAIL_CSKYDEF_RTTI_DECLS.
