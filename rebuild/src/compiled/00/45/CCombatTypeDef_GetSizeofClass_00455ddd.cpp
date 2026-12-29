// Leaf: ?GetSizeofClass@CCombatTypeDef@@UAEKXZ
// Size mode: 0x00455DDD is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCOMBATTYPEDEF_RTTI_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATTYPEDEF
#include "engine/CCombatTypeDef.h"
unsigned long CCombatTypeDef::GetSizeofClass()
{
    return 0xacUL;
}
// Flatten route (flatten_pilot v4, NF324): CCombatTypeDef_GetSizeofClass -> CCombatTypeDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CCombatTypeDef.h opt-in FABLE_RETAIL_CCOMBATTYPEDEF, FABLE_RETAIL_CCOMBATTYPEDEF_RTTI_DECLS (preamble of CCombatTypeDef_Transfer_0046f7c8.cpp).
