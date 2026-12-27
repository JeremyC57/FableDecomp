// CTCSearchableContainer::OnSerialise(CPersistContext& context, bool loading) -- the container that rewards the hero, then the number of searches that are left
// Leaf: ?OnSerialise@CTCSearchableContainer@@MAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00812370, 53 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE

#include "engine/CPersistContext.h"
#include "engine/CTCSearchableContainer.h"

void CTCSearchableContainer::OnSerialise(CPersistContext& context, bool full)
{
    CTCContainerRewardHero::OnSerialise(context, full);
    long none = 0;
    context.Transfer("NumberOfTimesToSearch", NumberOfSearchesRemaining, none);
}
