//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00493d16 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?push_back@?$list@PBVCMessageEvent@@V?$allocator@PBVCMessageEvent@@@std@@@std@@QAEXABQBVCMessageEvent@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CMessageEventManager.h"

#pragma optimize("s", on)
namespace std {
typedef const CMessageEvent* EventPtr;
template<> list<EventPtr>::iterator list<EventPtr>::insert(iterator position, const EventPtr& value);
template<> inline void list<EventPtr>::push_back(const EventPtr& value)
{
    insert(end(), value);
}
}

// Fidelity: scaffolding, not retail. Retain this specialization's own address.
namespace {
typedef std::list<std::EventPtr> MessageList;
typedef void (MessageList::*PushBack)(const std::EventPtr&);
PushBack PushAddress() { return &MessageList::push_back; }
}
