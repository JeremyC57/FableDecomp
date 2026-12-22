// CSB::CreateLineList(std::vector<C3DVector>&) -- does nothing
// Leaf: ?CreateLineList@CSB@@UAEXAAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A19CE0.
// Identity: slot 3 of vftable 0x0129CC1C, RTTI .?AVCSB@@.
// Name: the spelling is in FableWin.pdb (one PDB name set). Was the stand-in ?CSB_CreateLineList@@YGXH@Z (GEN5, 2026-12-22, kit GEN_CSB_1).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSB
#define FABLE_RETAIL_CSB_TABLES
#include "engine/CSB.h"

void CSB::CreateLineList(std::vector<C3DVector>&)
{
}
