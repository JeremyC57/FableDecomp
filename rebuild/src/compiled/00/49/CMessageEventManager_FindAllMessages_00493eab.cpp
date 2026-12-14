//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CMessageEventManager::FindAllMessages<CMessageEventFilter_IsOfType>(const CMessageEventFilter_IsOfType& filter, CMessagePtrList& found) -- append every event of the message list (+4) accepted by the filter (operator() @ 0x006AF1C0) to the output pointer list (push_back @ 0x00493D16), returning how many the output list now holds (an STLport size(): a walk of the list)
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00493EAB, length 81 bytes.
//   Callees: CMessageEventFilter_IsOfType::operator() @ 0x006AF1C0 (label propagated), list<CMessageEvent*>::push_back @ 0x00493D16 (thiscall, the pointer by const reference: the event pointer is spilled to the one frame slot and its address pushed). Size-optimised module with the frame pointer kept (`push ebp ; mov ebp,esp ; push ecx`, `leave`): optimize("s") + optimize("y", off). Shape: the manager in ebx, the node in esi and the event in edi, the count loop at the end, `ret 8`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00493eab (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$FindAllMessages@VCMessageEventFilter_IsOfType@@@CMessageEventManager@@QBE?BJABVCMessageEventFilter_IsOfType@@AAV?$list@PBVCMessageEvent@@V?$allocator@PBVCMessageEvent@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CMessageEventManager.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"

#pragma optimize("s", on)
namespace std {
typedef const CMessageEvent* EventPtr;
template<> inline size_t list<EventPtr>::size() const
{
    return distance(begin(), end());
}
template<> void list<EventPtr>::push_back(const EventPtr& value);
}

#pragma optimize("y", off)
template<> inline const long CMessageEventManager::FindAllMessages<CMessageEventFilter_IsOfType>(
    const CMessageEventFilter_IsOfType& filter, std::list<const CMessageEvent*>& found) const
{
    for (std::list<CMessageEvent>::const_iterator it = Messages.begin(); it != Messages.end(); ++it) {
        const CMessageEvent& event = *it;
        if (filter(event))
            found.push_back(&event);
    }
    return found.size();
}

// Fidelity: scaffolding, not retail. Retain this specialization's own address.
namespace {
typedef const long (CMessageEventManager::*Find)(const CMessageEventFilter_IsOfType&,std::list<const CMessageEvent*>&) const;
Find FindAddress() { return &CMessageEventManager::FindAllMessages<CMessageEventFilter_IsOfType>; }
}
