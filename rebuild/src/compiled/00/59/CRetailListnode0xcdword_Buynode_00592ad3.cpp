// std::list<NUISystem::CEditBox*>::_M_create_node(const value_type& __x) -- STLport 4.6 stl/_list.h: a malloc'd 12-byte node whose value (+0x08) is constructed in place
// Leaf: ?_M_create_node@?$list@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@IAEPAU?$_List_node@PAVCEditBox@NUISystem@@@2@ABQAVCEditBox@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00592AD3, 26 bytes, `ret 4`; size-optimised unit. Callee: malloc 0x00BFEA0E.
// Caller: list<NUISystem::CEditBox*>::insert 0x005931B5 (landed).
// Form: as row 0x00578F1A (the same template function), shared headers.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NUISystem { class CEditBox; }
#pragma optimize("s", on)
template std::_List_node<NUISystem::CEditBox*>* std::list<NUISystem::CEditBox*>::_M_create_node(NUISystem::CEditBox* const&);
