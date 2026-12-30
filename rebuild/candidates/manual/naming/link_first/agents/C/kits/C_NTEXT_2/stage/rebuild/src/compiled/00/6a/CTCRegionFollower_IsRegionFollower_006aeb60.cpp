// CTCRegionFollower::IsRegionFollower(const CThing* thing) const -- whether the thing stands in the list of followers
// Leaf: ?IsRegionFollower@CTCRegionFollower@@QBE_NPBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AEB60, 57 bytes, `ret 4`. Callee: CBaseIntelligentPointer::GetPItem 0x00A01B50 on each node (+8).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCREGIONFOLLOWER
#define FABLE_RETAIL_CTCREGIONFOLLOWER_FOLLOWERLIST
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCRegionFollower.h"
bool CTCRegionFollower::IsRegionFollower(const CThing* thing) const
{
    if (thing) {
        for (std::list<CIntelligentPointer<CThing> >::const_iterator it = Followers.begin(); it != Followers.end(); ++it) {
            if ((*it).Get() == thing)
                return true;
        }
    }
    return false;
}
