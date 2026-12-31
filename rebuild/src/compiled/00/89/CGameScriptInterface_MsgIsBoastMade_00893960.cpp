// CGameScriptInterface::MsgIsBoastMade(long boast) -- true when a "boast made" message (0x29) carrying this boast id occurred between the current and the maximum world frame
// Leaf: ?MsgIsBoastMade@CGameScriptInterface@@UBE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00893960, length 99 bytes.
// Callees: the two frame getters @ 0x006E7510 / 0x006E7530 (both labelled GetMaxWorldFrameForMessages),
// CMessageEventManager::FindMostRecentMessage<CFilter_Bind3<IsOfType, HasExtraData, OccuredBetween>> @ 0x008ABF20 through CWorld+0x60.
// Shape: the filter is the chain `IsOfType(0x29) && HasExtraData(boast) && OccuredBetween(frame, maxFrame)`; the 0x18-byte frame
// holds HasExtraData at +8, OccuredBetween at +0xc..+0x10 and the Bind3 pointers at +0x14..+0x1c, while VC builds the IsOfType
// temporary in the dead argument slot (after copying the boast id out of it); `neg ; sbb ; neg` for `message != 0`.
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
#include "engine/CFilter_Bind3.h"

class CMessageEventFilter_HasExtraData : public std::unary_function<CMessageEvent, bool> {
public:
    CMessageEventFilter_HasExtraData(long extra_data) : ExtraData(extra_data) { }
    bool operator()(const CMessageEvent& event) const;
private:
    long ExtraData;
};

bool CGameScriptInterface::MsgIsBoastMade(long boast) const
{
    long first = GetMinWorldFrameForMessages();
    long last = GetMaxWorldFrameForMessages();
    CMessageEventManager& manager = World->GetMessageEventManager();
    const CMessageEvent* message = manager.FindMostRecentMessage(
        CFilter_Bind3<CMessageEventFilter_IsOfType, CMessageEventFilter_HasExtraData, CMessageEventFilter_OccuredBetween>(
            CMessageEventFilter_IsOfType(MESSAGE_EVENT_BOAST_MADE), CMessageEventFilter_HasExtraData(boast), CMessageEventFilter_OccuredBetween(first, last)));
    return message != 0;
}
