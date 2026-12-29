// std::_Rb_tree<long, pair<const long, NUISystem::CComponent*>, ...>::insert_unique(iterator position, const value_type& v) -- STLport hinted unique insert of map<long, NUISystem::CComponent*>: begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBJPAVCComponent@NUISystem@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005940EC, 319 bytes, thiscall `ret 0Ch` (hidden iterator result, position, v), frame pointer.
// Identity (proven): its only caller is the jump-free forwarder 0x00594821, bound ?insert@?$map@J...QAE?AU?$_Rb_tree_iterator@...@U32@ABU?$pair@...
//   (map<long, NUISystem::CComponent*>::insert(iterator, const value_type&) -> _M_t.insert_unique(position, v)).
// Callees: _Rb_global<bool>::_M_increment 0x004292C0 / _M_decrement 0x004294E2 (cdecl, the iterator steps), _M_insert 0x00593BD6,
//   insert_unique(const value_type&) 0x00593C5E.
// Shape (family K001, representative 0x0042C1C1): the landed speed-TU hinted insert 0x00AD5030 in a frame/size TU, its iterator
//   ++/-- going through the _Rb_global helpers; the signed key compares (jle / jl / setl). The helpers' STLport bodies come
//   with stlport/fable_map.h, out of line: VC7.1 then sees they write no memory and keeps v's key in a register across the steps.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
namespace std {
template _Rb_tree<long, pair<const long, NUISystem::CComponent*>, _Select1st<pair<const long, NUISystem::CComponent*> >, less<long>, allocator<pair<const long, NUISystem::CComponent*> > >::iterator _Rb_tree<long, pair<const long, NUISystem::CComponent*>, _Select1st<pair<const long, NUISystem::CComponent*> >, less<long>, allocator<pair<const long, NUISystem::CComponent*> > >::insert_unique(_Rb_tree<long, pair<const long, NUISystem::CComponent*>, _Select1st<pair<const long, NUISystem::CComponent*> >, less<long>, allocator<pair<const long, NUISystem::CComponent*> > >::iterator, const pair<const long, NUISystem::CComponent*>&);
}
