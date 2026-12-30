// CTCAvoidRegionExit::UpdateMarkers() -- clear the two static thing lists, then refill them from the thing search tools: every thing with TC type 99 in the current map, and every thing carrying a CTCActionUseScriptedHook (TC type 100)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E92D0, length 144 bytes.
// Leaf: ?UpdateMarkers@CTCAvoidRegionExit@@QAEXXZ
// NF535 item 4 probe (2026-11-30; F532-10 pattern): the self respelled from the made-up RebuildStaticThingLists (in no PDB name set) to its own
//   class's PDB name ?UpdateMarkers@CTCAvoidRegionExit@@QAEXXZ (Ego_r.pdb + FableWin.pdb), the spelling the table binds at this address. Binder 0x007E9460; engine/CTCAvoidRegionExit.h declares UpdateMarkers.
// Label correction: the manifest's "CCreatureAction_UnsheatheToShowToSheatheTrophy::FinishAction" is propagated; the only
// callers are CTCAvoidRegionExit::vfunc_9 @ 0x007E9460 (behind the one-shot static flag 0x013BAEF0) and 0x007E9913, both
// with a CTCAvoidRegionExit in ecx, so this is a CTCAvoidRegionExit member that builds its class-static lists.
// Callees: the static list clear @ 0x004B8050 (STLport list<CIntelligentPointer<CThing>>::clear: 4-byte list objects at
// 0x013BAEFC / 0x013BAEF8), CTCBase::PeekWorldMap @ 0x00686D20 (`[g_pMainGameComponent]+0x28`, landed naming), the world
// map's current-map getter @ 0x004FB150 (`[ecx+9Ch]`), CTCBase::GetThingSearchTools @ 0x00686D90 (tail jump through the
// main game component), CThingSearchTools::GetAllThings<CThing, list, CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>>
// @ 0x007EA040 and GetAllThings<..., CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook>> @ 0x007EA0E0.
// Shape: the filters are temporaries in the call (frame: HasTC type +0, InMap {world map, map} +4, Bind2 {&HasTC, &InMap}
// +0xc; the second call's leaf-type filter reuses the +0 slot). VC evaluates the InMap arguments right to left, so the
// current-map chain (kept in edi) is fetched before the plain world-map fetch, and the search-tools fetch comes last.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE      // 0x004B8050
#define FABLE_RETAIL_THING_IN_REGION_PASS33
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_AVOID_REGION_FRAME_PASS29
#include "engine/CThing.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingSearchTools.h"
#include "engine/CTCAvoidRegionExit.h"
class CWorldMap { public:
    long GetLoadedRegion() const;                  // 0x004FB150 (`mov eax,[ecx+9Ch]`)
};
void CTCAvoidRegionExit::UpdateMarkers()
{
    EntranceMarkers.clear();
    ExitMarkers.clear();
    PeekThingSearchTools().GetAllThings<CThing>(
        CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InRegion>(CThingFilter_HasTC(TCI_REGION_ENTRANCE), CThingFilter_InRegion(PeekWorldMap(), PeekWorldMap().GetLoadedRegion())),
        EntranceMarkers);
    PeekThingSearchTools().GetAllThings<CThing>(CThingFilter_HasTC(TCI_REGION_EXIT), ExitMarkers);
}
