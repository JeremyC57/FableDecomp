// CGameScriptInterface::MsgOnRegionPreunload @ 0x008934F0: the name of the region of the most recent "region pre-unload" message in the frame window (from the previous frame)
// The frame window is [GetMinWorldFrameForMessages, GetMaxWorldFrameForMessages] (minus one where retail subtracts it); the search is
// CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween> > (0x008ABED0).
// PLAN7 Q1 (2026-12-18): the body now calls the message classes from their shared headers in place of the row-local stand-ins
// (CMessageEventManager_Retail, CMessageEvent_Retail, the CanBeSeenOrHeard filter model); kit Q1_GSI_2 proves it against HEAD.
// Leaf: ?MsgOnRegionPreunload@CGameScriptInterface@@UBE_NAAVCCharString@@@Z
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
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CREGION
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CWorld.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"

bool CGameScriptInterface::MsgOnRegionPreunload(CCharString& region_name) const
{
    long first = GetMinWorldFrameForMessages() - 1;
    long last = GetMaxWorldFrameForMessages();
    CMessageEventManager& manager = World->GetMessageEventManager();
    const CMessageEvent* message = manager.FindMostRecentMessage(
        CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween>(
            CMessageEventFilter_IsOfType(MESSAGE_EVENT_REGION_PREUNLOAD), CMessageEventFilter_OccuredBetween(first, last)));
    if (message) {
        region_name = World->PeekWorldMap().GetRegion(message->ExtraData).GetName();
        return true;
    }
    return false;
}
