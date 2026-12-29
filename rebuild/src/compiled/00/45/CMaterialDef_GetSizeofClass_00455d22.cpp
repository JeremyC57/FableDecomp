// Leaf: ?GetSizeofClass@CMaterialDef@@UAEKXZ
// Size mode: 0x00455D22 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CMATERIALDEF_RTTI_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CMaterialDef.h"
typedef unsigned long ulong;


unsigned long CMaterialDef::GetSizeofClass()
{
    return 0x98;
}
// Flatten route (flatten_pilot v4, NF324): CMaterialDef_GetSizeofClass -> CMaterialDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CMaterialDef.h opt-in FABLE_RETAIL_CMATERIALDEF_RTTI_DECLS (preamble of CMaterialDef_GetRandomBerserkedSwordHitParticleEffect_008ee720.cpp).
