// STLport list<const CMessageEvent*>: _M_create_node, insert(iterator, const value&) and push_back as the size-optimised (/Os) bodies of
// their retail out-of-line copies 0x00493A40 (26 B), 0x00493C7D (37 B, calls _M_create_node) and 0x00493D16 (26 B, calls insert).
// Fidelity: scaffolding, not retail (EXTRA_RULES 2026-11-20, size-pragma scaffolding for pick-any copies). A /O2 TU that instantiates
// these members (Codex pass 33 row 0x00605CE0 CTCInventoryMap::UpdateVisitedRegions, through CMessageEventManager::FindAllMessages)
// emits /O2 pick-any copies (28 / 53 / 45 B) that differ from the retail ones (pass 33 RECONCILE: pk_all NEQ at all three). The three
// conditions of the rule:
//   - only these three COMDATs change: measured on 0x00605CE0's object with and without this header (c32x/tools/coff.py section hashes;
//     the row's own bytes and every other section unchanged);
//   - the owner rows set the same pragma themselves: 0x00493A40, 0x00493C7D and 0x00493D16 each compile their body after
//     `#pragma optimize("s", on)` (the same statements as below; they keep their callee declaration-only, which VC7.1 /Os reproduces here
//     with the callee visible: measured EQ);
//   - the block below ends with `#pragma optimize("", on)` (VC7.1 has no push / pop for optimize), so a row that includes this header must
//     not set a row-head optimize pragma before its include.
// Include after stlport/fable_containers.h and before any header whose code instantiates these members (pass 33 rows kit g43, 2026-12-14).
#ifndef FABLE_STLPORT_MESSAGE_EVENT_LIST_SIZE_H
#define FABLE_STLPORT_MESSAGE_EVENT_LIST_SIZE_H
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
class CMessageEvent;
namespace std {
template<> inline _List_node<const CMessageEvent*>* list<const CMessageEvent*>::_M_create_node(const CMessageEvent* const& value)
{
    _List_node<const CMessageEvent*>* node = this->_M_node.allocate(1);
    new ((void*)&node->_M_data) const CMessageEvent*(value);
    return node;
}
template<> inline list<const CMessageEvent*>::iterator list<const CMessageEvent*>::insert(iterator position, const CMessageEvent* const& value)
{
    _List_node<const CMessageEvent*>* node = _M_create_node(value);
    _List_node_base* next = position._M_node;
    _List_node_base* previous = next->_M_prev;
    node->_M_next = next;
    node->_M_prev = previous;
    previous->_M_next = node;
    next->_M_prev = node;
    return iterator(node);
}
template<> inline void list<const CMessageEvent*>::push_back(const CMessageEvent* const& value)
{
    insert(end(), value);
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif // FABLE_STLPORT_MESSAGE_EVENT_LIST_SIZE_H
