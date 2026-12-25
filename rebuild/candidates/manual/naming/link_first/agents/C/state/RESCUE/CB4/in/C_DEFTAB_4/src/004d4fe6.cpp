// CInterestingToVillagersDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CInterestingToVillagersDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4FE6.
// Name: slot 20 of the class table 0x0123C6D4; FableWin.pdb 0x01BB07B4 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_FIND_INTERESTING
#include "fable_string.h"
#include "engine/CInterestingToVillagersDef.h"
#pragma optimize("s", on)

unsigned long CInterestingToVillagersDef::GetSizeofClass()
{
    return sizeof(CInterestingToVillagersDef);
}
