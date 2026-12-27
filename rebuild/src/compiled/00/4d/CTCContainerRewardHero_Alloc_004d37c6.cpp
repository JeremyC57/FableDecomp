// CTCContainerRewardHero::Alloc(CThing& thing) -- makes the component
// Leaf: ?Alloc@CTCContainerRewardHero@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D37C6, 29 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCCONTAINER
#define FABLE_RETAIL_VT_CTCCONTAINERREWARDHERO
#include "engine/ETCInterfaceType.h"
#include "engine/CTCContainerRewardHero.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCContainerRewardHero::Alloc(CThing& thing)
{
    return new CTCContainerRewardHero(thing);
}
