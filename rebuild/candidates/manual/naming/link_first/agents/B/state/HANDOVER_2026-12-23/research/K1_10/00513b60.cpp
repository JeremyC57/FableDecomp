// std::list<long,std::allocator<long> >::_M_insert_dispatch<_List_iterator<long,_Const_traits<long> > >(iterator position, const_iterator first, const_iterator last, const __false_type&) -- STLport range insert: insert a copy of every element of [first, last) before position
// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@PAVCThingAICreature@@U?$_Const_traits@PAVCThingAICreature@@@std@@@std@@@?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@QAEXU?$_List_iterator@PAVCThingAICreature@@U?$_Nonconst_traits@PAVCThingAICreature@@@std@@@1@U?$_List_iterator@PAVCThingAICreature@@U?$_Const_traits@PAVCThingAICreature@@@std@@@1@1ABU__false_type@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00513B60, 66 bytes, `ret 10h` (thiscall; `this` is never read -- the node
//   allocator is empty).
// Callers: 0x00514E18 (list::insert(pos, first, last): the tag temporary homed in its dead `last` slot, `pos` built in
//   the argument area by the iterator's user copy constructor, the const iterators pushed as plain words), 0x00515E83
//   (the list copy constructor `insert(begin(), x.begin(), x.end())`), 0x005175CC, 0x00517EDF, 0x0051C00D. One COMDAT
//   for every list of 4-byte elements (ICF): modelled as list<long>. Catalog label "std_list_link_nodes" is descriptive.
// Callee: malloc @ 0x00BFEA0E (node allocate(1) = malloc(0x0C)).
// Shape: STLport 4.5 `for (; first != last; ++first) insert(position, *first);` with insert(pos, x) and
//   _M_create_node inlined: the placement null test on &node->_M_data, then `prev = pos->_M_prev` read before
//   `node->_M_next = pos` (GOTCHAS 24b), ++first follows _M_next.
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_NOINLINE
#include "stlport/fable_containers.h"
class CThingAICreature;
typedef std::list<CThingAICreature*> TList;
template void TList::_M_insert_dispatch<TList::const_iterator>(TList::iterator, TList::const_iterator, TList::const_iterator, const std::__false_type&);
