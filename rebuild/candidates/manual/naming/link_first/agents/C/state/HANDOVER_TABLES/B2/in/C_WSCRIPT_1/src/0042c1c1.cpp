// std::_Rb_tree<NUISystem::CManager::EUsedKeys, pair<const NUISystem::CManager::EUsedKeys, long>, ...>::insert_unique(iterator position, const value_type& v) -- STLport hinted unique insert of map<NUISystem::CManager::EUsedKeys, long>: begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@W4EUsedKeys@CManager@NUISystem@@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@U?$_Select1st@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@@5@U?$less@W4EUsedKeys@CManager@NUISystem@@@5@V?$allocator@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@@5@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@@2@@2@U32@ABU?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042C1C1, 319 bytes, thiscall `ret 0Ch` (hidden iterator result, position, v), frame pointer.
// Identity (proven): its only caller is the jump-free forwarder 0x0042CE29, bound ?insert@?$map@W4EUsedKeys@CManager@NUISystem@@...QAE?AU?$_Rb_tree_iterator@...@U32@ABU?$pair@...
//   (map<NUISystem::CManager::EUsedKeys, long>::insert(iterator, const value_type&) -> _M_t.insert_unique(position, v)).
// Callees: _Rb_global<bool>::_M_increment 0x004292C0 / _M_decrement 0x004294E2 (cdecl, the iterator steps), _M_insert 0x0042BA99,
//   insert_unique(const value_type&) 0x0042BB21.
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
template _Rb_tree<NUISystem::CManager::EUsedKeys, pair<const NUISystem::CManager::EUsedKeys, long >, _Select1st<pair<const NUISystem::CManager::EUsedKeys, long > >, less<NUISystem::CManager::EUsedKeys >, allocator<pair<const NUISystem::CManager::EUsedKeys, long > > >::iterator _Rb_tree<NUISystem::CManager::EUsedKeys, pair<const NUISystem::CManager::EUsedKeys, long >, _Select1st<pair<const NUISystem::CManager::EUsedKeys, long > >, less<NUISystem::CManager::EUsedKeys >, allocator<pair<const NUISystem::CManager::EUsedKeys, long > > >::insert_unique(_Rb_tree<NUISystem::CManager::EUsedKeys, pair<const NUISystem::CManager::EUsedKeys, long >, _Select1st<pair<const NUISystem::CManager::EUsedKeys, long > >, less<NUISystem::CManager::EUsedKeys >, allocator<pair<const NUISystem::CManager::EUsedKeys, long > > >::iterator, const pair<const NUISystem::CManager::EUsedKeys, long >&);
}
