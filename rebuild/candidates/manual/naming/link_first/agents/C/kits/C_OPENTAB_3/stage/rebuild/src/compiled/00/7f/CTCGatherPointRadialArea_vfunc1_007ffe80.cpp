// CTCGatherPointRadialArea::OnSerialiseLeaf(CPersistContext&) -- loads or saves GatherRadius
// Leaf: ?OnSerialiseLeaf@CTCGatherPointRadialArea@@MAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FFE80, slot 30 of the class table 0x012422E4. Callee: CPersistContext::Transfer<float> 0x00410620.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCGatherPointRadialArea.h"
#include "engine/CPersistContext.h"

void CTCGatherPointRadialArea::OnSerialiseLeaf(CPersistContext& context)
{
    context.Transfer("GatherRadius", GatherRadius, 0.0f);
}
