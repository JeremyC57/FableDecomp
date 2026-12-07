// std::list<NUISystem::CList*>::erase(iterator) -- STLport 4.6 _list.h: unlink the node, destroy the (pointer) element, free the node,
// return the next position
// Leaf: ?erase@?$list@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@QAE?AU?$_List_iterator@PAVCList@NUISystem@@U?$_Nonconst_traits@PAVCList@NUISystem@@@std@@@2@U32@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053C7B9, 32 bytes, thiscall (hidden result pointer and the position by value, `ret 8`): prev->next =
//   next, next->prev = prev, free 0x00BFEA14, *result = next.
// Identity: called with ecx = 0x013B8A98 (NUISystem::CList::GPreviousSelected, std::list<NUISystem::CList*>) by CList::Die 0x00536AAB,
//   ~CList 0x0053B87C and pop_front 0x0053C7E8 (landed stdlist_popfront_0053c7d9.cpp, which already binds this spelling).
// Was: the free __stdcall stand-in ?std_list_node_unlink@@YGXPAPAULinkedListNodeOverlay@@PAU1@@Z (catalog label std_list_node_unlink).
// Model: the shared STLport list, erase kept out of line (FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE), by explicit instantiation.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE
#include "stlport/fable_containers.h"
namespace NUISystem { class CList; }
template std::list<NUISystem::CList*>::iterator std::list<NUISystem::CList*>::erase(std::list<NUISystem::CList*>::iterator);
