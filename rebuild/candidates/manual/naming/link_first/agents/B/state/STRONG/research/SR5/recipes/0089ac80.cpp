// Leaf: ?MsgOnLevelUnloaded@CGameScriptInterface@@UBE_NAAV?$list@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// CGameScriptInterface::MsgOnLevelUnloaded(std::list<CCharString>& levels) const -- collect every "level unloaded" message (type 0x25) seen or heard since the previous frame, append each one's level script name to the list, and say whether the list holds any name
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0089AC80, length 256 bytes (+ int3 padding), `ret 4`.
// Callees: malloc @ 0x00BFEA0E / free @ 0x00BFEA14 (the STLport list allocator), the message frame getters
//   0x006E7510 / 0x006E7530 (landed MsgOn* family), CMessageEventManager::FindAllMessages<CFilter_Bind2<IsOfType,
//   CanBeSeenOrHeard>>(const filter&, list<CMessageEvent*>*) @ 0x006178F0 (compiled below as a same-TU stand-in so VC7.1
//   knows the out list's node word is neither written nor kept -- retail keeps it in edi and reuses its slot),
//   the filters' operator() @ 0x006AF1C0 / 0x006AF180, CWorld virtual slot 13 (+0x34) GetWorldMap,
//   CWorldMap::GetLevelScriptName(long) @ 0x004FCFC0, CCharString(const CCharString&) @ 0x0099EC30.
// Layout: STLport list nodes {next +0, prev +4, data +8}; the message's level (map) number at +0x3c; the manager's
//   message list at +0x04 (CWorld +0x60).
// Shape: the message list is built first, the frame window is (current - 1, max), the manager read into a local
//   before the filters (landed MsgOnExpressionPerformed 0x00893B00 form), push_back = insert(end(), name) with end()
//   read before the node allocation, the result `!levels.empty()` taken before the message list is destroyed.
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_MESSAGE_EVENT_LIST_OWNERS_PASS32
#define FABLE_RETAIL_VISITED_REGIONS_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CWORLDMAP_LEVELSCRIPTNAME_PASS32
#define FABLE_RETAIL_NSCRIPT
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_message_event_list_size.h"
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/EMessageEventType.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"

bool CGameScriptInterface::MsgOnLevelUnloaded(std::list<CCharString>& levels) const
{
    std::list<const CMessageEvent*> messages;
    long min_frame = GetMinWorldFrameForMessages() - 1;
    long max_frame = GetMaxWorldFrameForMessages();
    CMessageEventManager& manager = World->GetMessageEventManager();
    manager.FindAllMessages(
        GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_LEVEL_UNLOADED), CMessageEventFilter_OccuredBetween(min_frame, max_frame)), messages);
    for (std::list<const CMessageEvent*>::iterator it = messages.begin(); it != messages.end(); ++it) {
        const CMessageEvent* message = *it;
        levels.push_back(World->PeekWorldMap().GetLevelScriptName(message->ExtraData));
    }
    return !levels.empty();
}
