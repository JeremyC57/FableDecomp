// Flags: /O2 /Oy /W3
// Leaf: ?UpdateVisitedRegions@CTCInventoryMap@@IAEXJJ@Z
// Coordinator edit (pass 33 rows kit g43, 2026-12-14): stlport/fable_message_event_list_size.h included after fable_containers.h, so the
//   list<const CMessageEvent*> copies this object emits (_M_create_node / insert / push_back, pick-any through FindAllMessages) are the
//   retail /Os bodies of 0x00493A40 / 0x00493C7D / 0x00493D16 (pass 33 RECONCILE: pk_all NEQ). Codex text otherwise unchanged.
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
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_COMPONENT_COUNTED_POINTER_OWNERS_PASS32
#define FABLE_RETAIL_MESSAGE_EVENT_LIST_OWNERS_PASS32
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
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
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCINVENTORYMAP_REGIONDESCRIPTION
#define FABLE_RETAIL_CTCINVENTORYMAP_REGIONDESCRIPTION_ALL
#include "stlport/fable_containers.h"
#include "stlport/fable_message_event_list_size.h"
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"
#include "fable_string.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CTCInventoryMap.h"
#include "engine/CMessageEvent.h"
#include "engine/EMessageEventType.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"

#ifndef FABLE_TEST_DECLARATIONS_00605CE0
void CTCInventoryMap::UpdateVisitedRegions(long min_frame, long max_frame)
{
    std::list<const CMessageEvent*> events_load;
    GetWorld().GetMessageEventManager().FindAllMessages(
        GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_REGION_LOADED),
                       CMessageEventFilter_OccuredBetween(min_frame, max_frame)), events_load);
    for (std::list<const CMessageEvent*>::iterator it = events_load.begin(); it != events_load.end(); ++it) {
        std::vector<long>::iterator found = std::find(VisitedRegions.begin(), VisitedRegions.end(), (*it)->ExtraData);
        GenerateDataTimer = 15;
        if (found == VisitedRegions.end())
            VisitedRegions.push_back((*it)->ExtraData);
    }
    if (FirstTimeCheckingCurrentRegion) {
        std::vector<long>::iterator found = std::find(VisitedRegions.begin(), VisitedRegions.end(),
            PeekWorld().PeekWorldMap().GetRegionNumberMapIsIn(GetParentThing().GetCurrentMapNumber()));
        if (found == VisitedRegions.end()) {
            VisitedRegions.push_back(PeekWorld().PeekWorldMap().GetRegionNumberMapIsIn(GetParentThing().GetCurrentMapNumber()));
            CCountedPointer<NUISystem::CComponent> pmini_map = NUISystem::CManager::GetInstance()->CreateComponent("UI_MAP_MENU_MINI_MAP_TEMPLATE", false);
            CreateMiniMapMarkers(pmini_map.Get(), GetWorld().GetWorldMap().GetRegion(
                PeekWorld().PeekWorldMap().GetRegionNumberMapIsIn(GetParentThing().GetCurrentMapNumber())));
            CCountedPointer<NUISystem::CComponent> pdescription = NUISystem::CManager::GetInstance()->CreateComponent("UI_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE", false);
            ConstructRegionDescription(pdescription.Get(), GetWorld().GetWorldMap().GetRegion(
                PeekWorld().PeekWorldMap().GetRegionNumberMapIsIn(GetParentThing().GetCurrentMapNumber())), false);
        }
        FirstTimeCheckingCurrentRegion = false;
    }
    if (GenerateDataTimer == 0) {
        GenerateDataTimer = -1;
        CCountedPointer<NUISystem::CComponent> pmini_map = NUISystem::CManager::GetInstance()->CreateComponent("UI_MAP_MENU_MINI_MAP_TEMPLATE", false);
        CreateMiniMapMarkers(pmini_map.Get(), GetWorld().GetWorldMap().GetRegion(
            PeekWorld().PeekWorldMap().GetRegionNumberMapIsIn(GetParentThing().GetCurrentMapNumber())));
        CCountedPointer<NUISystem::CComponent> pdescription = NUISystem::CManager::GetInstance()->CreateComponent("UI_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE", false);
        ConstructRegionDescription(pdescription.Get(), GetWorld().GetWorldMap().GetRegion(
            PeekWorld().PeekWorldMap().GetRegionNumberMapIsIn(GetParentThing().GetCurrentMapNumber())), false);
    } else if (GenerateDataTimer > 0) {
        --GenerateDataTimer;
    }
}

#endif
