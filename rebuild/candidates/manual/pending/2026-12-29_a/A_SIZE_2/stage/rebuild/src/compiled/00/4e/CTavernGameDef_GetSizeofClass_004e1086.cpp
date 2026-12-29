// Leaf: ?GetSizeofClass@CTavernGameDef@@UAEKXZ
// Size mode: 0x004E1086 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CTavernGameDef.h"
unsigned long CTavernGameDef::GetSizeofClass()
{
    return 420;
}
// Flatten route (flatten_pilot v4, NF324): CTavernGameDef_GetSizeofClass -> CTavernGameDef::GetSizeofClass, the RTTI-placed PDB member; class model: engine/CTavernGameDef.h under its default branch (preamble of CTCTavernGame_GetWinPhrase_005ea100.cpp).
