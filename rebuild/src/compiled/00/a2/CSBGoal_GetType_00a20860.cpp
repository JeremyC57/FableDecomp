// CSBGoal::GetType() -- returns ESB_GOAL
// Leaf: ?GetType@CSBGoal@@UAE?AW4ESB_TYPE@CSB@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A20860.
// Identity: slot 2 of vftable 0x0129CC34, RTTI .?AVCSBGoal@@.
// Name: the spelling is in FableWin.pdb (one PDB name set). Was the stand-in ?CSBGoal_GetType@@YIHXZ (GEN5, 2026-12-22, kit GEN_CSB_1).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSB
#define FABLE_RETAIL_CSB_TABLES
#include "engine/CSBGoal.h"

CSB::ESB_TYPE CSBGoal::GetType()
{
    return ESB_GOAL;
}
