// Leaf: ?GetSizeofClass@CThingShotDef@@UAEKXZ
// Size mode: 0x00458D69 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTHINGSHOTDEF_RTTI_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CThingShotDef.h"
unsigned long CThingShotDef::GetSizeofClass()
{
    return 172;
}
// Flatten route (flatten_pilot v4, NF324): CThingShotDef_GetSizeofClass -> CThingShotDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CThingShotDef.h opt-in FABLE_RETAIL_CTHINGSHOTDEF_RTTI_DECLS (preamble of CCreatureActionHeroLoadRangedWeapon_PerformAction_0078b070.cpp).
