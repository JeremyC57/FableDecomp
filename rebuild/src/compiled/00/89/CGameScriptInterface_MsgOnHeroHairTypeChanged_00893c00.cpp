// CGameScriptInterface::MsgOnHeroHairTypeChanged @ 0x00893C00: the def name of the new hair type in the most recent "hair type changed" message for the area (0x10 -> type 0x39, 0x80 -> 0x3A, else 0x3B) in the frame window
// The frame window is [GetMinWorldFrameForMessages, GetMaxWorldFrameForMessages] (minus one where retail subtracts it); the search is
// CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween> > (0x008ABED0).
// PLAN7 Q1 (2026-12-18): the body now calls the message classes from their shared headers in place of the row-local stand-ins
// (CMessageEventManager_Retail, CMessageEvent_Retail, the CanBeSeenOrHeard filter model); kit Q1_GSI_2 proves it against HEAD.
// Leaf: ?MsgOnHeroHairTypeChanged@CGameScriptInterface@@UBE_NW4EClothingCoversArea@@AAVCCharString@@@Z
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
#define FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CWorld.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CDefString.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"

bool CGameScriptInterface::MsgOnHeroHairTypeChanged(EClothingCoversArea area, CCharString& hair_type_name) const
{
    long first = GetMinWorldFrameForMessages();
    long last = GetMaxWorldFrameForMessages();
    CMessageEventManager& manager = World->GetMessageEventManager();
    if (area == COVERS_BODY_AREA_HEAD) {
        const CMessageEvent* message = manager.FindMostRecentMessage(
            CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween>(
                CMessageEventFilter_IsOfType(MESSAGE_EVENT_HAIR_TYPE_CHANGED), CMessageEventFilter_OccuredBetween(first, last)));
        if (message) {
            CCharString text = DefinitionManager->GetDefNameFromGlobalIndex(message->ExtraData).GetString();
            hair_type_name = text;
            return true;
        }
    } else if (area == COVERS_BODY_AREA_FACE) {
        const CMessageEvent* message = manager.FindMostRecentMessage(
            CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween>(
                CMessageEventFilter_IsOfType(MESSAGE_EVENT_BEARD_TYPE_CHANGED), CMessageEventFilter_OccuredBetween(first, last)));
        if (message) {
            CCharString text = DefinitionManager->GetDefNameFromGlobalIndex(message->ExtraData).GetString();
            hair_type_name = text;
            return true;
        }
    } else {
        const CMessageEvent* message = manager.FindMostRecentMessage(
            CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween>(
                CMessageEventFilter_IsOfType(MESSAGE_EVENT_MOUSTACHE_TYPE_CHANGED), CMessageEventFilter_OccuredBetween(first, last)));
        if (message) {
            CCharString text = DefinitionManager->GetDefNameFromGlobalIndex(message->ExtraData).GetString();
            hair_type_name = text;
            return true;
        }
    }
    return false;
}
