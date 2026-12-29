// std::_Rb_tree<long, pair<const long, EEngine2DLayer>, ...>::insert_unique(iterator position, const value_type& v) -- STLport hinted unique insert of map<long, EEngine2DLayer>: begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJW4EEngine2DLayer@@@std@@U?$_Select1st@U?$pair@$$CBJW4EEngine2DLayer@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJW4EEngine2DLayer@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJW4EEngine2DLayer@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJW4EEngine2DLayer@@@std@@@2@@2@U32@ABU?$pair@$$CBJW4EEngine2DLayer@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042C300, 319 bytes, thiscall `ret 0Ch` (hidden iterator result, position, v), frame pointer.
// Identity (proven): its only caller is the jump-free forwarder 0x0042CE46, bound ?insert@?$map@J...QAE?AU?$_Rb_tree_iterator@...@U32@ABU?$pair@...
//   (map<long, EEngine2DLayer>::insert(iterator, const value_type&) -> _M_t.insert_unique(position, v)).
// Callees: _Rb_global<bool>::_M_increment 0x004292C0 / _M_decrement 0x004294E2 (cdecl, the iterator steps), _M_insert 0x0042BBA7,
//   insert_unique(const value_type&) 0x0042BC2F.
// Shape (family K001, representative 0x0042C1C1): the landed speed-TU hinted insert 0x00AD5030 in a frame/size TU, its iterator
//   ++/-- going through the _Rb_global helpers; the signed key compares (jle / jl / setl). The text is the one of
//   stlport/fable_map.h (FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY), instantiated here; VC7.1 sees that the step functions
//   write no memory and keeps v's key in a register across the steps.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#include "stlport/fable_map.h"
#include "engine/NUISystem_CManager.h"
namespace std {
template _Rb_tree<long, pair<const long, EEngine2DLayer >, _Select1st<pair<const long, EEngine2DLayer > >, less<long >, allocator<pair<const long, EEngine2DLayer > > >::iterator _Rb_tree<long, pair<const long, EEngine2DLayer >, _Select1st<pair<const long, EEngine2DLayer > >, less<long >, allocator<pair<const long, EEngine2DLayer > > >::insert_unique(_Rb_tree<long, pair<const long, EEngine2DLayer >, _Select1st<pair<const long, EEngine2DLayer > >, less<long >, allocator<pair<const long, EEngine2DLayer > > >::iterator, const pair<const long, EEngine2DLayer >&);
}
