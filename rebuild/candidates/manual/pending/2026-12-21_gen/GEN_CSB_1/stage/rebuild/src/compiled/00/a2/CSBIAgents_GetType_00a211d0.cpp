// CSBIAgents::GetType() -- returns ESBI_AGENTS
// Leaf: ?GetType@CSBIAgents@@UAE?AW4ESB_TYPE@CSB@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A211D0.
// Identity: slot 2 of vftable 0x0129CC94, RTTI .?AVCSBIAgents@@.
// Name: the spelling is in FableWin.pdb (one PDB name set). Was the stand-in ?CSBIAgents_GetType@@YIHXZ (GEN5, 2026-12-22, kit GEN_CSB_1).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSB
#define FABLE_RETAIL_CSB_TABLES
#define FABLE_RETAIL_CSTEERINGAGENT_ACCESSORS
#define FABLE_RETAIL_CSBIAGENTS_PROCESS_PASS28
#include "engine/CSBIAgents.h"

CSB::ESB_TYPE CSBIAgents::GetType()
{
    return ESBI_AGENTS;
}
