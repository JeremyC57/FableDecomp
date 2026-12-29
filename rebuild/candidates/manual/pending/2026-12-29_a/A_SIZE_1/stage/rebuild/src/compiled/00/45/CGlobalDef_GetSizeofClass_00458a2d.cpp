// Leaf: ?GetSizeofClass@CGlobalDef@@UAEKXZ
// Size mode: 0x00458A2D is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CGlobalDef.h"
unsigned long CGlobalDef::GetSizeofClass()
{
    return 336;
}
// Flatten route (flatten_pilot v4, NF324): CGlobalDef_GetSizeofClass -> CGlobalDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CGlobalDef.h under its default branch (preamble of CDefinitionManager_GetDef_0043feb0.cpp).
