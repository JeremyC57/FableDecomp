// CInterestingToVillagersDef::Transfer(CPersistContext&) -- loads or saves Interest
// Leaf: ?Transfer@CInterestingToVillagersDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE916, 16 bytes, compiled for size, slot 18 of the class table 0x0123C6D4 (RTTI .?AVCInterestingToVillagersDef@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. It calls CPersistContext::Transfer<float> 0x00431061.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_FIND_INTERESTING
#include "engine/CPersistContext.h"
#include "engine/CInterestingToVillagersDef.h"
#pragma optimize("s", on)

void CInterestingToVillagersDef::Transfer(CPersistContext& context)
{
    context.Transfer(Interest);
}
