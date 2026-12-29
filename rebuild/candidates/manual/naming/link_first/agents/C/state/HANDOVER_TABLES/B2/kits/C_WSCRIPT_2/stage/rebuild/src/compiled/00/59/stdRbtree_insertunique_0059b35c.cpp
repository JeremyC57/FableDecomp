// std::_Rb_tree<FRONTEND_SCREEN, pair<const FRONTEND_SCREEN, NUISystem::CComponent*>, ...>::insert_unique(iterator position, const value_type& v) -- STLport hinted unique insert of map<FRONTEND_SCREEN, NUISystem::CComponent*>: begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@W4FRONTEND_SCREEN@@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4FRONTEND_SCREEN@@@3@V?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059B35C, 319 bytes, thiscall `ret 0Ch` (hidden iterator result, position, v), frame pointer.
// Identity (proven): its only caller is the jump-free forwarder 0x0059B559, bound ?insert@?$map@W4FRONTEND_SCREEN@@...QAE?AU?$_Rb_tree_iterator@...@U32@ABU?$pair@...
//   (map<FRONTEND_SCREEN, NUISystem::CComponent*>::insert(iterator, const value_type&) -> _M_t.insert_unique(position, v)).
// Callees: _Rb_global<bool>::_M_increment 0x004292C0 / _M_decrement 0x004294E2 (cdecl, the iterator steps), _M_insert 0x0059B1BE,
//   insert_unique(const value_type&) 0x0059B246.
// Shape (family K001, representative 0x0042C1C1): the landed speed-TU hinted insert 0x00AD5030 in a frame/size TU, its iterator
//   ++/-- going through the _Rb_global helpers; the signed key compares (jle / jl / setl). The helpers' STLport bodies come
//   with stlport/fable_map.h, out of line: VC7.1 then sees they write no memory and keeps v's key in a register across the steps.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
#include "engine/FRONTEND_SCREEN.h"
namespace std {
template _Rb_tree<FRONTEND_SCREEN, pair<const FRONTEND_SCREEN, NUISystem::CComponent*>, _Select1st<pair<const FRONTEND_SCREEN, NUISystem::CComponent*> >, less<FRONTEND_SCREEN>, allocator<pair<const FRONTEND_SCREEN, NUISystem::CComponent*> > >::iterator _Rb_tree<FRONTEND_SCREEN, pair<const FRONTEND_SCREEN, NUISystem::CComponent*>, _Select1st<pair<const FRONTEND_SCREEN, NUISystem::CComponent*> >, less<FRONTEND_SCREEN>, allocator<pair<const FRONTEND_SCREEN, NUISystem::CComponent*> > >::insert_unique(_Rb_tree<FRONTEND_SCREEN, pair<const FRONTEND_SCREEN, NUISystem::CComponent*>, _Select1st<pair<const FRONTEND_SCREEN, NUISystem::CComponent*> >, less<FRONTEND_SCREEN>, allocator<pair<const FRONTEND_SCREEN, NUISystem::CComponent*> > >::iterator, const pair<const FRONTEND_SCREEN, NUISystem::CComponent*>&);
}
