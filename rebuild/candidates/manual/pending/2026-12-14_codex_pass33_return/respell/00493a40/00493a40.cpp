// Leaf: ?_M_create_node@?$list@PBVCMessageEvent@@V?$allocator@PBVCMessageEvent@@@std@@@std@@IAEPAU?$_List_node@PBVCMessageEvent@@@2@ABQBVCMessageEvent@@@Z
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
template<> inline _List_node<EventPtr>* list<EventPtr>::_M_create_node(const EventPtr& value)
{
    _List_node<EventPtr>* node = this->_M_node.allocate(1);
    new ((void*)&node->_M_data) EventPtr(value);
    return node;
}

}

// Fidelity: scaffolding, not retail. Retain this specialization's own address.
namespace {
struct EventListAccess : std::list<std::EventPtr> {
    typedef std::_List_node<std::EventPtr>* (std::list<std::EventPtr>::*Create)(const std::EventPtr&);
    static Create Self() { return &EventListAccess::_M_create_node; }
};
EventListAccess::Create NodeAddress() { return EventListAccess::Self(); }
}
