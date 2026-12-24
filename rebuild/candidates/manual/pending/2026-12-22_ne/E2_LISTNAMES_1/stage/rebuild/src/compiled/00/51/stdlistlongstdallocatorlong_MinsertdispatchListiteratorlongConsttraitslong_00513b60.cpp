// std::list<CThingAICreature*>::_M_insert_dispatch(position, first, last, __false_type) -- STLport 4.6: insert a copy of each element of a range
// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@PAVCThingAICreature@@U?$_Const_traits@PAVCThingAICreature@@@std@@@std@@@?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@QAEXU?$_List_iterator@PAVCThingAICreature@@U?$_Nonconst_traits@PAVCThingAICreature@@@std@@@1@U?$_List_iterator@PAVCThingAICreature@@U?$_Const_traits@PAVCThingAICreature@@@std@@@1@1ABU__false_type@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00513B60, 66 bytes, `ret 10h` (thiscall; `this` is never read: the node allocator is empty).
// Identity: every caller serves list<CThingAICreature*>: 0x00514E18 (its insert(position, first, last)), 0x00515E83 (its copy constructor
//   0x00515E50, landed with this callee spelling), 0x005175CC, 0x00517EDF, 0x0051C00D. The two callers with a list<long> (0x00706C53,
//   0x0057979B) call 0x005794C3. Until 2026-12-24 this row carried the list<long> instance's name.
// Callee: malloc 0x00BFEA0E (node allocate(1)); insert and _M_create_node are expanded.
// The body is stlport/fable_containers.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingAICreature;
typedef std::list<CThingAICreature*> TList;
template void TList::_M_insert_dispatch<TList::const_iterator>(TList::iterator, TList::const_iterator, TList::const_iterator, const std::__false_type&);
