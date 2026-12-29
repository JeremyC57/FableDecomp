// CAIStateGroup_WanderAroundShops::AllowPriorityOverlap() -- true: another group may take over
// Leaf: ?AllowPriorityOverlap@CAIStateGroup_WanderAroundShops@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009000EF, 3 bytes, thiscall; slot 4 of the class table 0x0128BE4C. Name and access: Ego_r.pdb and FableWin.pdb.
// Class (account C, 2026-12-26): engine/CAIStateGroup_WanderAroundShops.h, in place of a stand-in function or class.
// Size mode: 0x009000EF is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_WANDERAROUNDSHOPS
#include "engine/CAIStateGroup_WanderAroundShops.h"

bool CAIStateGroup_WanderAroundShops::AllowPriorityOverlap()
{
    return true;
}
