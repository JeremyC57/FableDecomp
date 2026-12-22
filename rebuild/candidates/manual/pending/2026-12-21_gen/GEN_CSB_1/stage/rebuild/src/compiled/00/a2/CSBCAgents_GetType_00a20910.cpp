// CSBCAgents::GetType() -- returns ESBC_AGENTS
// Leaf: ?GetType@CSBCAgents@@UAE?AW4ESB_TYPE@CSB@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A20910.
// Identity: slot 2 of vftable 0x0129CC7C, RTTI .?AVCSBCAgents@@.
// Name: the spelling is in FableWin.pdb (one PDB name set). Was the stand-in ?CSBCAgents_GetType@@YIHXZ (GEN5, 2026-12-22, kit GEN_CSB_1).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSB
#define FABLE_RETAIL_CSB_TABLES
#include "engine/CSBCAgents.h"

CSB::ESB_TYPE CSBCAgents::GetType()
{
    return ESBC_AGENTS;
}
