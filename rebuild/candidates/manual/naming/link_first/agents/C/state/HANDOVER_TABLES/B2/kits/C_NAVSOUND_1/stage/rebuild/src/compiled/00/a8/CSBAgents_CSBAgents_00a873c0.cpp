// CSBAgents::CSBAgents(const std::vector<const CSteeringAgent*>& agents, const CSteeringAgent*) -- keeps the address of the list of agents; the second argument is not used
// Leaf: ??0CSBAgents@@QAE@ABV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@PBVCSteeringAgent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A873C0, 18 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Caller: CSteeringAgent::CSteeringAgent, at 0x00A1C7D8.
// Class tables: 0x0129DEBC (CSBAgents) and 0x0129CC1C (CSB).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSB
#define FABLE_RETAIL_CSB_TABLES
#define FABLE_RETAIL_CSBAGENTS_CTOR
#include "engine/CSBAgents.h"

CSBAgents::CSBAgents(const std::vector<const CSteeringAgent*>& agents, const CSteeringAgent*)
    : Agents(&agents)
{
}
