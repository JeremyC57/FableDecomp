// Leaf: ?GetSizeofClass@CEnvironmentDef@@UAEKXZ
// Size mode: 0x004558D9 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENVIRONMENTDEF_PARENT
#include "fable_string.h"
#include "engine/CEnvironmentDef.h"
unsigned long CEnvironmentDef::GetSizeofClass()
{
    return 0x134;
}
// Flatten route (flatten_pilot v4, NF324): CEnvironmentDef_GetSizeofClass -> CEnvironmentDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CEnvironmentDef.h under FABLE_RETAIL_CENVIRONMENTDEF_PARENT (preamble of CEnvironmentDef_CEnvironmentDef_004558bf.cpp).
