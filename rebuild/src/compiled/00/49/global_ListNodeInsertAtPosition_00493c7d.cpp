//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00493c7d (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?insert@?$list@PBVCMessageEvent@@V?$allocator@PBVCMessageEvent@@@std@@@std@@QAE?AU?$_List_iterator@PBVCMessageEvent@@U?$_Nonconst_traits@PBVCMessageEvent@@@std@@@2@U32@ABQBVCMessageEvent@@@Z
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
template<> _List_node<EventPtr>* list<EventPtr>::_M_create_node(const EventPtr& value);
template<> inline list<EventPtr>::iterator list<EventPtr>::insert(iterator position, const EventPtr& value)
{
    _List_node<EventPtr>* node = _M_create_node(value);
    _List_node_base* next = position._M_node;
    _List_node_base* previous = next->_M_prev;
    node->_M_next = next;
    node->_M_prev = previous;
    previous->_M_next = node;
    next->_M_prev = node;
    return iterator(node);
}

}

// Fidelity: scaffolding, not retail. Retain this specialization's own address.
namespace {
typedef std::list<std::EventPtr> MessageList;
typedef MessageList::iterator (MessageList::*Insert)(MessageList::iterator,const std::EventPtr&);
Insert InsertAddress() { return &MessageList::insert; }
}
