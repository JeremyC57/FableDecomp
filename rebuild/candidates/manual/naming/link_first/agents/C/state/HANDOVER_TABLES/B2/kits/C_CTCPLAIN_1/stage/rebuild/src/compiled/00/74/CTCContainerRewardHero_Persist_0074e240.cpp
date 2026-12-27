// CTCContainerRewardHero::OnSerialise(CPersistContext& context, bool loading) -- the flag RewardEnabled when the second argument is set, then the items of the container
// Leaf: ?OnSerialise@CTCContainerRewardHero@@MAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074E240, 58 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCContainer::OnSerialise 0x008ED2B0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCCONTAINER
#define FABLE_RETAIL_VT_CTCCONTAINERREWARDHERO
#include "engine/ETCInterfaceType.h"
#include "engine/CPersistContext.h"
#include "engine/CTCContainerRewardHero.h"

void CTCContainerRewardHero::OnSerialise(CPersistContext& context, bool full)
{
    if (full)
        context.Transfer("RewardEnabled", Enabled, true);
    CTCContainer::OnSerialise(context, full);
}
