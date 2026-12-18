// CGameScriptInterface::MsgOnTavernGameFinished(const CScriptThing&) const @ 0x008941A0: a MESSAGE_EVENT_TAVERN_GAME_FINISHED (0x40) message in the frame window whose originator is the alive given thing.
// The frame window is [GetMinWorldFrameForMessages, GetMaxWorldFrameForMessages]; the search is CMessageEventManager::FindMostRecentMessage
// <CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween> > (0x008ABED0), as the landed MsgOnHeroUsedGuildSeal 0x00893E20.
// PLAN7 Q1 (2026-12-18): the body now defines the member on engine/CGameScriptInterface.h under its PDB name (Ego_r.pdb / FableWin.pdb),
// with the callee classes from their shared headers in place of the row-local stand-ins (kit Q1_GSI_1 proves it against HEAD).
// Leaf: ?MsgOnTavernGameFinished@CGameScriptInterface@@UBE_NABVCScriptThing@@@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENT_ORIGINATOR_ORIGINAL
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
#include "engine/ThingAlive.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"

bool CGameScriptInterface::MsgOnTavernGameFinished(const CScriptThing& winner) const
{
    long first = GetMinWorldFrameForMessages();
    long last = GetMaxWorldFrameForMessages();
    CMessageEventManager& manager = World->GetMessageEventManager();
    const CMessageEvent* message = manager.FindMostRecentMessage(
        CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween>(
            CMessageEventFilter_IsOfType(MESSAGE_EVENT_TAVERN_GAME_FINISHED), CMessageEventFilter_OccuredBetween(first, last)));
    return message && IS_THING_ALIVE(winner.GetPThing()) && winner.GetPThing() == message->GetPOriginator<CThing>();
}
