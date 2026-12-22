// Leaf: ?UpdateRegionsCorrespondances@CTCInventoryMap@@AAEXJJ@Z
// CTCInventoryMap::UpdateRegionsCorrespondances(long startFrame, long endFrame) -- pairs up the region-left (0x26) and region-entered (0x27) messages of the frame window, newest first, and records every new (to, from) region pair in the map's correspondence list unless either orientation is already there
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FC0C0, 524 bytes, `ret 8`. Speed TU (no pragmas, no frame pointer).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (STLport list allocator), CTCBase::GetWorld 0x00686A70,
//   CMessageEventManager::FindAllMessages<CFilter_Bind2<IsOfType, OccuredBetween>> 0x006178F0 (shared body visible),
//   the filters' operator() 0x006AF1C0 / 0x006AF180, CWorld slot 13 (+0x34) GetWorldMap, CWorldMap::GetRegion 0x004FC180.
// Shape: the search goes through an inline CWorld::FindAllMessages(filter, list&) wrapper, so the filter temporaries are
//   stored before GetWorld and the pushes follow it (the IsOfType temporaries land in the dead argument slots); both
//   lists walk newest first (reverse iterators kept in the argument slots); the first find leaves a `bool absent = true`
//   cleared when it hits, and end() is read once into a named local reused by the second compare and the insert.
// Layout: CWorld +0x60 message manager (engine/CWorld.h); STLport list nodes {next, prev, data +8}; the message's map
//   number +0x3C; local view of CTCInventoryMap: region-correspondence list<pair<const CRegion*, const CRegion*>> +0x24C.
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_PAIR_EQUALITY_PASS32
#define FABLE_RETAIL_STLP_FIND_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_CTCINVENTORYMAP_QUESTMARKERS
#define FABLE_RETAIL_CTCINVENTORYMAP_FRAMEUPDATE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_MESSAGE_EVENT_LIST_OWNERS_PASS32
#define FABLE_RETAIL_VISITED_REGIONS_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_message_event_list_size.h"
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCInventoryMap.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/EMessageEventType.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"

void CTCInventoryMap::UpdateRegionsCorrespondances(long min_frame, long max_frame)
{
    std::list<const CMessageEvent*> lefts;
    std::list<const CMessageEvent*> entereds;
    GetWorld().GetMessageEventManager().FindAllMessages(
        GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_REGION_LOADED), CMessageEventFilter_OccuredBetween(min_frame, max_frame)), lefts);
    GetWorld().GetMessageEventManager().FindAllMessages(
        GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_REGION_UNLOADED), CMessageEventFilter_OccuredBetween(min_frame, max_frame)), entereds);
    typedef std::list<const CMessageEvent*>::reverse_iterator riterator;
    riterator left = lefts.rbegin();
    riterator entered = entereds.rbegin();
    for (; entered != entereds.rend(); ++left, ++entered) {
        const CMessageEvent* from = *left;
        const CMessageEvent* to = *entered;
        const CRegion* a = &GetWorld().PeekWorldMap().GetRegion(from->ExtraData);
        const CRegion* b = &GetWorld().PeekWorldMap().GetRegion(to->ExtraData);
        bool absent = true;
        std::list<std::pair<const CRegion*, const CRegion*> >::iterator it = std::find(RegionsCorrespondances.begin(), RegionsCorrespondances.end(), std::pair<const CRegion*, const CRegion*>(a, b));
        std::list<std::pair<const CRegion*, const CRegion*> >::iterator last = RegionsCorrespondances.end();
        if (it != last)
            absent = false;
        if (std::find(RegionsCorrespondances.begin(), RegionsCorrespondances.end(), std::pair<const CRegion*, const CRegion*>(b, a)) == last && absent)
            RegionsCorrespondances.insert(last, std::pair<const CRegion*, const CRegion*>(b, a));
    }
}
