// CGameScriptInterface::MsgOnLeavingQuestStartScreen @ 0x0089AE30: whether a "leaving quest start screen" message (type 0x49) in the frame window comes from a live thing whose CTCQuestCompletionUI (TCI_QUEST_COMPLETION_UI) script name is quest_name
// The frame window is [GetMinWorldFrameForMessages, GetMaxWorldFrameForMessages] (minus one where retail subtracts it); the search is
// CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween> > (0x008ABED0).
// PLAN7 Q1 (2026-12-18): the body now calls the message classes from their shared headers in place of the row-local stand-ins
// (CMessageEventManager_Retail, CMessageEvent_Retail, the CanBeSeenOrHeard filter model); kit Q1_GSI_2 proves it against HEAD.
// Leaf: ?MsgOnLeavingQuestStartScreen@CGameScriptInterface@@UBE_NAAVCCharString@@@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_VISITED_REGIONS_PASS32
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CMESSAGEEVENT_ORIGINATOR_ORIGINAL
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_POSTBOAST
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_GETSCRIPTNAME
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CWorld.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCQuestCompletionUI.h"

bool CGameScriptInterface::MsgOnLeavingQuestStartScreen(CCharString& quest_name) const
{
    long first = GetMinWorldFrameForMessages();
    long last = GetMaxWorldFrameForMessages();
    CMessageEventManager& manager = World->GetMessageEventManager();
    const CMessageEvent* message = manager.FindMostRecentMessage(
        CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween>(
            CMessageEventFilter_IsOfType(MESSAGE_EVENT_LEAVING_QUEST_START_SCREEN), CMessageEventFilter_OccuredBetween(first, last)));
    if (message) {
        CThing* thing = message->GetPOriginator<CThing>();
        CTCQuestCompletionUI* quest_completion_ui;
        if (thing && !thing->IsDead() && thing->GetTC(&quest_completion_ui)) {
            if (quest_completion_ui->GetScriptName() == quest_name)
                return true;
        }
    }
    return false;
}
