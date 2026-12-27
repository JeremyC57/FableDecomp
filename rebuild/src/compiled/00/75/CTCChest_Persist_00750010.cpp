// CTCChest::OnSerialise(CPersistContext& context, bool loading) -- the items of the container, then the flag ChestOpen
// Leaf: ?OnSerialise@CTCChest@@UAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00750010, 50 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCContainer::OnSerialise 0x008ED2B0.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCCONTAINER
#define FABLE_RETAIL_VT_CTCCONTAINERREWARDHERO
#define FABLE_RETAIL_VT_CTCCHEST
#include "engine/CThing.h"
#include "engine/CPersistContext.h"
#include "engine/CTCChest.h"

void CTCChest::OnSerialise(CPersistContext& context, bool full)
{
    CTCContainer::OnSerialise(context, full);
    context.Transfer("ChestOpen", ChestOpen, false);
}
