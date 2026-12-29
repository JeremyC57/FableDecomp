// Leaf: ?GetSizeofClass@CHeroCombatDef@@UAEKXZ
// Size mode: 0x00458B7B is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CHeroCombatDef.h"
unsigned long CHeroCombatDef::GetSizeofClass()
{
    return 328;
}
// Flatten route (flatten_pilot v4, NF324): CHeroCombatDef_GetSizeofClass -> CHeroCombatDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CHeroCombatDef.h under FABLE_RETAIL_FIRE_RANGED_WEAPON (preamble of anonymousnamespace_GetDamageMultiplierFromThingAtBuildUpTime_00789ce0.cpp).
