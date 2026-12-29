// Leaf: ?GetSizeofClass@CThingObjectDef@@UAEKXZ
// Size mode: 0x00459129 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE
#include "engine/CThingObjectDef.h"
unsigned long CThingObjectDef::GetSizeofClass()
{
    return 156;
}
// Flatten route (flatten_pilot v4, NF324): CThingObjectDef_GetSizeofClass -> CThingObjectDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CThingObjectDef.h under FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE (preamble of CThingObjectDef_Validate_00680050.cpp).
