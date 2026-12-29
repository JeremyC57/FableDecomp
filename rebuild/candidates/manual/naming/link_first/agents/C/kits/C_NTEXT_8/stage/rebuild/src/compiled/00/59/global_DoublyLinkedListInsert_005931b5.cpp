// std::list<NUISystem::CEditBox*>::insert(iterator __position, const value_type& __x) -- STLport 4.6 stl/_list.h: link a new node in front of position, return an iterator to it
// Leaf: ?insert@?$list@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@QAE?AU?$_List_iterator@PAVCEditBox@NUISystem@@U?$_Nonconst_traits@PAVCEditBox@NUISystem@@@std@@@2@U32@ABQAVCEditBox@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005931B5; size-optimised unit. Callee: _M_create_node 0x00592AD3 (landed). Caller: push_back 0x005939EE (landed).
// Form: as row 0x0042AB33 (the same template function), shared headers.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NUISystem { class CEditBox; }
#pragma optimize("s", on)
template std::list<NUISystem::CEditBox*>::iterator std::list<NUISystem::CEditBox*>::insert(std::list<NUISystem::CEditBox*>::iterator, NUISystem::CEditBox* const&);
