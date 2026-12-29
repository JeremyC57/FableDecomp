// Leaf: ?GetSizeofClass@CTargetingDef@@UAEKXZ
// Size mode: 0x004538E5 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTARGETINGDEF_RTTI_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTargetingDef.h"
typedef unsigned long ulong;

unsigned long CTargetingDef::GetSizeofClass()
{
    return 0x90;
}
// Flatten route (flatten_pilot v4, NF324): CTargetingDef_GetSizeofClass -> CTargetingDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CTargetingDef.h opt-in FABLE_RETAIL_CTARGETINGDEF_RTTI_DECLS (preamble of CTCTargetingAI_BulletTimeFrameUpdate_004ddaa4.cpp).
