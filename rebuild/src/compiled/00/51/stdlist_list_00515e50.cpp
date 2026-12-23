// std::list::list(const list& x) -- (list<CThingAICreature* >) STLport copy constructor: zero the node proxy, malloc the 0xC-byte sentinel and link it to itself, then insert(begin(), x.begin(), x.end()) through the out-of-line _M_insert_dispatch
// Leaf: ??0?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00515E50, 63 bytes (+ int3 padding to 64), thiscall, `ret 4`, returns this.
// Identity: list<CThingAICreature* > -- proven; evidence: its _M_insert_dispatch 0x00513B60 is landed-proven list<CThingAICreature*>::_M_insert_dispatch (the landed pair<CThingBuilding* const, list<CThingAICreature*> >::pair copy 0x00517590 and map insert 0x0051BF90 call it); 12-byte nodes = links + a 4-byte pointer; no direct caller (unreferenced COMDAT).
// Label: the manifest's "StdList_InitializeAndCopyFrom" is propagated across byte-identical bodies; this is the STLport 4.6 list copy
//   constructor (`ret 4`, one `const list&` argument whose node pointer gives x.begin() / x.end()).
// Callees: malloc @ 0x00BFEA0E (_STLP_alloc_proxy::allocate(1) of the 0xC-byte _List_node), then
//   list::_M_insert_dispatch<const_iterator>(iterator pos, const_iterator first, const_iterator last, const __false_type&)
//   @ 0x00513B60 (`ret 10h`).
// Body: STLport 4.6 `list(const list& x) : _List_base(x.get_allocator()) { insert(begin(), x.begin(), x.end()); }` with
//   `_List_base(a) : _M_node(a, (_Node*)0) { _Node* n = _M_node.allocate(1); n->_M_next = n; n->_M_prev = n;
//   _M_node._M_data = n; }`. The non-const iterator's user copy constructor (`_List_iterator(const iterator&)`) builds
//   `pos` in its argument slot (`push ecx ; mov ecx,esp ; mov [ecx],eax`); the const_iterators (implicit copy) are pushed
//   as plain words; the empty __false_type dispatch tag is homed in the dead `x` slot.
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33
#include "stlport/fable_containers.h"
class CThingAICreature;
template std::list<CThingAICreature*>::list(const std::list<CThingAICreature*>&);
