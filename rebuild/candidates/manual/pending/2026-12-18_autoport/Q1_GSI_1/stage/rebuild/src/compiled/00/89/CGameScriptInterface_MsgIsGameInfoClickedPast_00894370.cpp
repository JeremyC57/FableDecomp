// CGameScriptInterface::MsgIsGameInfoClickedPast() const @ 0x00894370: whether a MESSAGE_EVENT_GAME_INFO_CLICK_PAST (0x12) message is in the frame window.
// The frame window is [GetMinWorldFrameForMessages, GetMaxWorldFrameForMessages]; the search is CMessageEventManager::FindMostRecentMessage
// <CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween> > (0x008ABED0), as the landed MsgOnHeroUsedGuildSeal 0x00893E20.
// PLAN7 Q1 (2026-12-18): the body now defines the member on engine/CGameScriptInterface.h under its PDB name (Ego_r.pdb / FableWin.pdb),
// with the callee classes from their shared headers in place of the row-local stand-ins (kit Q1_GSI_1 proves it against HEAD).
// Leaf: ?MsgIsGameInfoClickedPast@CGameScriptInterface@@UBE_NXZ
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
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CWorld.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"

bool CGameScriptInterface::MsgIsGameInfoClickedPast() const
{
    long first = GetMinWorldFrameForMessages();
    long last = GetMaxWorldFrameForMessages();
    CMessageEventManager& manager = World->GetMessageEventManager();
    if (manager.FindMostRecentMessage(
            CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween>(
                CMessageEventFilter_IsOfType(MESSAGE_EVENT_GAME_INFO_CLICK_PAST), CMessageEventFilter_OccuredBetween(first, last))))
        return true;
    return false;
}
