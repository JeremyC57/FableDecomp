// Leaf: ?MsgOnChestOpeningCancelled@CGameScriptInterface@@UBE_NXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_ORIGINAL_LOCAL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/EMessageEventType.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CGameScriptInterface.h"

bool CGameScriptInterface::MsgOnChestOpeningCancelled() const
{
    long min_frame = GetMinWorldFrameForMessages();
    long max_frame = GetMaxWorldFrameForMessages();
    CMessageEventManager& manager = World->GetMessageEventManager();
    const CMessageEvent* pevent = manager.FindMostRecentMessage(
        CMessageEventFilter_IsOfType(MESSAGE_EVENT_CHEST_OPENING_CANCELLED));
    if (pevent) {
        manager.RemoveMessage(pevent);
        return true;
    }
    return false;
}
