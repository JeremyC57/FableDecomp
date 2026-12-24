// CTCRegionFollower::GetFollowers(std::vector<CThing*>& things) -- drops the dead entries of the follower list, then appends every follower thing to the caller's vector
// Leaf: ?GetFollowers@CTCRegionFollower@@QAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AEE40, 90 bytes (`ret 4`). Caller: CWorld::UpdateRegionLoad 0x004A3740.
// Callees: CTCRegionFollower::CullNullFollowers 0x006AECF0, CBaseIntelligentPointer::GetPItem 0x00A01B50, vector<CThing*>::_M_insert_overflow 0x00436AC0.
// Shape: `things.push_back(follower.Get())` with push_back in place: the item is homed in the argument slot, which the empty __true_type
//   temporary shares. That needs the overflow body visible and out of line.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCREGIONFOLLOWER
#define FABLE_RETAIL_CTCREGIONFOLLOWER_REGIONLOAD
#define FABLE_RETAIL_CTCREGIONFOLLOWER_FOLLOWERLIST
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCRegionFollower.h"

void CTCRegionFollower::GetFollowers(std::vector<CThing*>& things)
{
    CullNullFollowers();
    for (std::list<CIntelligentPointer<CThing> >::iterator it = Followers.begin(); it != Followers.end(); ++it)
        things.push_back((*it).Get());
}
