// std::list<long>::insert(position, first, last) -- STLport 4.6: the range insert, forwards to _M_insert_dispatch with a __false_type tag
// Leaf: ??$insert@U?$_List_iterator@JU?$_Const_traits@J@std@@@std@@@?$list@JV?$allocator@J@std@@@std@@QAEXU?$_List_iterator@JU?$_Nonconst_traits@J@std@@@1@U?$_List_iterator@JU?$_Const_traits@J@std@@@1@1@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579786, 30 bytes, `ret 0Ch`, compiled for size.
// Callee: list<long>::_M_insert_dispatch 0x005794C3 (the tag temporary is homed in a dead argument byte).
// The body is stlport/fable_containers.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33   // list<long>::_M_insert_dispatch is called at its home 0x005794C3
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
// A template member takes the state at the end of the file.
#pragma optimize("s", on)
typedef std::list<long> TList;
template void TList::insert<TList::const_iterator>(TList::iterator, TList::const_iterator, TList::const_iterator);
