// Leaf: ?MsgOnLevelUnloaded@CGameScriptInterface@@UBE_NAAV?$list@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
#define FABLE_RETAIL_MESSAGE_EVENT_LIST_OWNERS_PASS32
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLDMAP_LEVELSCRIPTNAME_PASS32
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
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CMessageEvent.h"
#include "engine/EMessageEventType.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"

#include "engine/CGameScriptInterface.h"

bool CGameScriptInterface::MsgOnLevelUnloaded(std::list<CCharString>& unloaded_levels_list) const
{
    std::list<const CMessageEvent*> messages_list;
    long min_frame = GetMinWorldFrameForMessages() - 1;
    long max_frame = GetMaxWorldFrameForMessages();
    const CMessageEventManager& manager = World->GetMessageEventManager();
    long num_loaded_levels = manager.FindAllMessages(
        GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_LEVEL_UNLOADED),
                       CMessageEventFilter_OccuredBetween(min_frame, max_frame)), messages_list);
    for (std::list<const CMessageEvent*>::const_iterator it = messages_list.begin(); it != messages_list.end(); ++it) {
        const CMessageEvent* pevent = *it;
        unloaded_levels_list.push_back(World->PeekWorldMap().GetLevelScriptName(pevent->ExtraData));
    }
    return !unloaded_levels_list.empty();
}
