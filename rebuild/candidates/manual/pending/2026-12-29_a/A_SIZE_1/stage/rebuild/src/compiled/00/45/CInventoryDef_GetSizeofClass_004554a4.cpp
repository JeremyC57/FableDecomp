// Leaf: ?GetSizeofClass@CInventoryDef@@UAEKXZ

// Size mode: 0x004554A4 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CINVENTORYDEF_RTTI_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE         // real virtual CDefClassBase / CParentDefClassBase (vfptr at +0)
#include "engine/CInventoryDef.h"
unsigned long CInventoryDef::GetSizeofClass()
{
    return 0xa34;
}
// Flatten route (flatten_pilot v4, NF324): CInventoryDef_GetSizeofClass -> CInventoryDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CInventoryDef.h opt-in FABLE_RETAIL_CINVENTORYDEF_RTTI_DECLS (preamble of CInventoryDef_Transfer_004678e2.cpp).
