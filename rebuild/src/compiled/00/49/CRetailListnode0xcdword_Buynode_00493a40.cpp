//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CRetailList_node0xc_dword::_M_create_node(const long&) -- malloc a 0xc-byte node and placement-copy the dword value at +0x8
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00493A40, oracle length 26 bytes.
//   Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//   13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//   
//   Retail bytes:  push 0xc ; call malloc ; pop ecx ; lea ecx,[eax+0x8] ; test ecx,ecx ; je S ; mov edx,[esp+4] ; mov edx,[edx] ; mov [ecx],edx ; S: ret 4
//   Retail std::list node factory for a 4-byte scalar value: one malloc'd node (malloc @
//   0x00BFEA0E) whose value at +0x8 is placement-copied (hence the null test on the value
//   address); the node (malloc's result, still in eax) is returned. `this` (the list) is unused.
//   One of 10 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00493a40 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
