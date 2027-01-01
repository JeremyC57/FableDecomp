// CTCHeroStats::PrepareToKickHeroToMostRecentSafeRegion() -- nothing to do when the current region has a marker REGION_KICK_TO_POINT; else, if the hero has
//   left another region in which no fine is open and has an exit time for the current one, that exit time becomes the current frame
// Leaf: ?PrepareToKickHeroToMostRecentSafeRegion@CTCHeroStats@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057DE57, 302 bytes, thiscall, no arguments.
// Unit: a size unit like its neighbour KickHeroToMostRecentSafeRegion 0x0057DF85. The body of GetPFirstLeafThing 0x005800D6 is visible in it, as in the original: Fable.exe lets
//   frames_left share the stack word of kick_marker, which the compiler does only when it can see that the template does not keep the pointer.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_KICK_PASS23
#define FABLE_RETAIL_CTCHEROSTATS_PREPARETOKICK
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/C3DVector.h"
#include "engine/CTCHeroStats.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CRegion.h"
#include "engine/CThingMarker.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasDefName.h"
#include "engine/CThingFilter_HasScriptData.h"

#ifdef _MSC_VER
#pragma optimize("s", on)   // the unit of CTCHeroStats is a size unit; the shared list and tree iterators keep their speed bodies
#endif
void CTCHeroStats::PrepareToKickHeroToMostRecentSafeRegion()
{
    long most_recent_exit = 0;
    CCharString current_region(PeekWorldMap().GetRegion(PeekWorldMap().GetLoadedRegion()).GetName());
    CThingMarker* kick_marker;
    if (PeekThingSearchTools().GetPFirstLeafThing(
            GFFilter_Bind2(CThingFilter_HasDefName("REGION_KICK_TO_POINT"), CThingFilter_HasScriptData(current_region)),
            &kick_marker)) {
    } else {
        for (std::map<CCharString, MirroredCriminalStatus>::iterator i = OutstandingCrimes.begin(); i != OutstandingCrimes.end(); ++i) {
            long fine;
            long frames_left;
            GetOutstandingFineAndFramesLeft(i->first, fine, frames_left);
            if (fine == 0 && i->first != current_region) {
                if (i->second.LastTimeExited > most_recent_exit)
                    most_recent_exit = i->second.LastTimeExited;
            }
        }
        if (most_recent_exit != 0 && OutstandingCrimes[current_region].LastTimeExited > 0)
            OutstandingCrimes[current_region].LastTimeExited = GetWorld().GetFrame();
    }
}
