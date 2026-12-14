// Leaf: ?UpdateRegionsCorrespondances@CTCInventoryMap@@AAEXJJ@Z
#define FABLE_RETAIL_MESSAGE_EVENT_LIST_OWNERS_PASS32
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_CTCINVENTORYMAP_QUESTMARKERS
#define FABLE_RETAIL_CTCINVENTORYMAP_FRAMEUPDATE
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_VISITED_REGIONS_PASS32
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_PAIR_EQUALITY_PASS32
#define FABLE_RETAIL_STLP_FIND_INPUT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCINVENTORYMAP_REGIONDESCRIPTION
#define FABLE_RETAIL_CTCINVENTORYMAP_REGIONDESCRIPTION_ALL
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"
#include "fable_string.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCInventoryMap.h"
#include "engine/CMessageEvent.h"
#include "engine/EMessageEventType.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"


void CTCInventoryMap::UpdateRegionsCorrespondances(long min_frame, long max_frame)
{
    std::list<const CMessageEvent*> events_load, events_unload;
    GetWorld().GetMessageEventManager().FindAllMessages(
        GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_REGION_LOADED),
                       CMessageEventFilter_OccuredBetween(min_frame, max_frame)), events_load);
    GetWorld().GetMessageEventManager().FindAllMessages(
        GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_REGION_UNLOADED),
                       CMessageEventFilter_OccuredBetween(min_frame, max_frame)), events_unload);
    std::list<const CMessageEvent*>::reverse_iterator it_loaded = events_load.rbegin();
    std::list<const CMessageEvent*>::reverse_iterator it_unloaded = events_unload.rbegin();
    for (; it_unloaded != events_unload.rend(); ++it_loaded, ++it_unloaded) {
        const CMessageEvent* pmessage_event_load = *it_loaded;
        const CMessageEvent* pmessage_event_unload = *it_unloaded;
        const CRegion* region_loaded = &GetWorld().PeekWorldMap().GetRegion(pmessage_event_load->ExtraData);
        const CRegion* region_unloaded = &GetWorld().PeekWorldMap().GetRegion(pmessage_event_unload->ExtraData);
        typedef std::pair<const CRegion*, const CRegion*> Pair;
        bool add = true;
        std::list<Pair>::iterator found = std::find(RegionsCorrespondances.begin(), RegionsCorrespondances.end(), Pair(region_loaded, region_unloaded));
        std::list<Pair>::iterator last = RegionsCorrespondances.end();
        if (found != last)
            add = false;
        if (std::find(RegionsCorrespondances.begin(), RegionsCorrespondances.end(), Pair(region_unloaded, region_loaded)) == last && add)
            RegionsCorrespondances.insert(last, Pair(region_unloaded, region_loaded));
    }
}
