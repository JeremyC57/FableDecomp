// CGameScriptInterface::MsgOnBoastsMade(std::vector<std::pair<long, CCharString> >& boasts) const -- append (boast id, text) for every "boasts made" message (type 0x29) seen or heard since the previous frame; true when there was at least one
// Leaf: ?MsgOnBoastsMade@CGameScriptInterface@@UBE_NAAV?$vector@U?$pair@JVCCharString@@@std@@V?$allocator@U?$pair@JVCCharString@@@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008A9AE0, length 344 bytes (`ret 4`, bool in al, 8-aligned ebp frame).
// Callees: the frame getters 0x006E7510 / 0x006E7530, CMessageEventManager::FindAllMessages<CFilter_Bind2<IsOfType,
//   OccuredBetween>> @ 0x006178F0 (fills a std::list of message pointers) through CWorld+0x60, malloc @ 0x00BFEA0E /
//   free @ 0x00BFEA14 (the list sentinel and nodes), CCharString copy ctor/dtor @ 0x0099EC30 / 0x0099EAE0,
//   vector<pair<long, CCharString> >::_M_insert_overflow @ 0x0074FCE0.
// Identity: both PDBs; the retail vtable 0x01260F0C holds this address in slot 34.
// Layout: the message payload (+0x3C) points at {long id; ...; CCharString text at +0xC}.
// Shape: the Msg-family filter (the landed MsgOnRegionPreunload 0x008934F0 model, without the frame - 1); push_back
//   inlined (null-tested placement copy of the pair, finish += 8, else the overflow); the result is `list.size() != 0`
//   with the list destructor inlined into both returns.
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
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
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

struct CBoastPayload {
    long        m_id;                                   // +0x00
    long        _pad04[2];
    CCharString m_text;                                 // +0x0C
};

bool CGameScriptInterface::MsgOnBoastsMade(std::vector<std::pair<long, CCharString> >& boasts) const
{
    long min_frame = GetMinWorldFrameForMessages();
    long max_frame = GetMaxWorldFrameForMessages();
    CMessageEventManager& manager = World->GetMessageEventManager();
    std::list<const CMessageEvent*> messages;
    manager.FindAllMessages(
        GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_BOAST_MADE), CMessageEventFilter_OccuredBetween(min_frame, max_frame)), messages);
    for (std::list<const CMessageEvent*>::iterator it = messages.begin(); it != messages.end(); ++it) {
        const CBoastPayload* boast = (const CBoastPayload*)(*it)->ExtraData;
        boasts.push_back(std::pair<long, CCharString>(boast->m_id, boast->m_text));
    }
    if (messages.size() != 0)
        return true;
    return false;
}
