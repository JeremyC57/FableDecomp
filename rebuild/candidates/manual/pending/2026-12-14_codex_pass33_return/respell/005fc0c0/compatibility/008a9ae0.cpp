// Leaf: ?MsgOnBoastsMade@CGameScriptInterface@@UBE_NAAV?$vector@U?$pair@JVCCharString@@@std@@V?$allocator@U?$pair@JVCCharString@@@std@@@2@@std@@@Z
#define FABLE_RETAIL_MESSAGE_EVENT_LIST_OWNERS_PASS32
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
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
#include "engine/CWorld.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CMessageEvent.h"
#include "engine/EMessageEventType.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"

#include "engine/CGameScriptInterface.h"
#include "engine/CQuestManager.h"

bool CGameScriptInterface::MsgOnBoastsMade(std::vector<std::pair<long, CCharString> >& boasts) const
{
    long min_frame = GetMinWorldFrameForMessages();
    long max_frame = GetMaxWorldFrameForMessages();
    const CMessageEventManager& manager = World->GetMessageEventManager();
    std::list<const CMessageEvent*> msglist;
    manager.FindAllMessages(
        GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_BOAST_MADE),
                       CMessageEventFilter_OccuredBetween(min_frame, max_frame)), msglist);
    for (std::list<const CMessageEvent*>::iterator it = msglist.begin(); it != msglist.end(); ++it) {
        CQuestManager::CBoast* boast = reinterpret_cast<CQuestManager::CBoast*>((*it)->ExtraData);
        boasts.push_back(std::pair<long, CCharString>(boast->GetID(), boast->GetScriptName()));
    }
    if (msglist.size() != 0)
        return true;
    return false;
}
