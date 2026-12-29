// Leaf: ?GetSizeofClass@CVillageDef@@UAEKXZ
// Size mode: 0x004DFF9F is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CVillageDef.h"
unsigned long CVillageDef::GetSizeofClass()
{
    return 268;
}
// Flatten route (flatten_pilot v4, NF324): CVillageDef_GetSizeofClass -> CVillageDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CVillageDef.h under its default branch (preamble of CTCVillage_IsStoryTime_00658a80.cpp).
