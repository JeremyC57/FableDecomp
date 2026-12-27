// CContainerRewardHeroDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CContainerRewardHeroDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E2497.
// Name: slot 20 of the class table 0x012428B4; FableWin.pdb 0x01BA2798 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_CCONTAINERREWARDHERODEF_ALLOC
#define FABLE_RETAIL_CCONTAINERREWARDHERODEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CContainerRewardHeroDef.h"
#pragma optimize("s", on)

unsigned long CContainerRewardHeroDef::GetSizeofClass()
{
    return sizeof(CContainerRewardHeroDef);
}
