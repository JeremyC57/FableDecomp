// CSBAgents::GetType() -- returns ESB_AGENTS
// Leaf: ?GetType@CSBAgents@@UAE?AW4ESB_TYPE@CSB@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A88910.
// Identity: slot 2 of vftable 0x0129DEBC, RTTI .?AVCSBAgents@@.
// Name: the spelling is in FableWin.pdb (one PDB name set). Was the stand-in ?CSBAgents_GetType@@YIHXZ (GEN5, 2026-12-22, kit GEN_CSB_1).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSB
#define FABLE_RETAIL_CSB_TABLES
#include "engine/CSBAgents.h"

CSB::ESB_TYPE CSBAgents::GetType()
{
    return ESB_AGENTS;
}
