// std::_Rb_tree<K, pair<const K, T>, ...>::insert_unique(iterator position, const value_type& v) -- STLport 4.6 hinted unique insert of map<NUISystem::CComponent*, long>: begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@J@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@J@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@J@std@@@2@@2@U32@ABU?$pair@QAVCComponent@NUISystem@@J@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042C082, 319 bytes, thiscall `ret 0Ch` (hidden iterator result, position, v);
//   size-optimised tree TU with frame pointer (odd entry).
// Identity (proven): _Rb_tree<NUISystem::CComponent*, pair<NUISystem::CComponent* const, long >, ...>::insert_unique(iterator, const value_type&) of
//   map<NUISystem::CComponent*, long>; evidence: the instance's only caller is the map::insert(iterator, const value_type&) forwarder 0x0042CDC3, whose only caller is the landed std::map<NUISystem::CComponent*, long>::operator[] 0x0042D1B7 (used by the landed CTCInventoryClothing::SetClothingMappingToMenuEntry 0x0042D41E / CTCInventoryWeapons::SetWeaponMappingToMenuEntry 0x0042D405 on Ego_r.pdb ClothingItemMap / WeaponMenuItemMap, map<NUISystem::CComponent *, long>); node 0x18 bytes.
// Label: the manifest's "CMemoryAllocatorVariableSize_FindInsertPoint" is propagated across family H039 (six hinted map inserts).
// Callees (this instantiation): _M_insert 0x0042B98B (node creator 0x0042B5A8, `push 18h`: 0x10 + sizeof(value_type)),
//   insert_unique(v) 0x0042BA13; _Rb_global<bool>::_M_increment 0x004292C0 / _M_decrement 0x004294E2 (cdecl, shared).
// Shape: STLport 4.6 _tree.c verbatim; stlport/fable_map.h (FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY) instantiated here. The step functions
//   are defined in the TU, so VC7.1 sees that they write no memory and keeps v's key in edi across the `++after` call.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
namespace std {
template _Rb_tree<NUISystem::CComponent*, pair<NUISystem::CComponent* const, long >, _Select1st<pair<NUISystem::CComponent* const, long > >, less<NUISystem::CComponent* >, allocator<pair<NUISystem::CComponent* const, long > > >::iterator _Rb_tree<NUISystem::CComponent*, pair<NUISystem::CComponent* const, long >, _Select1st<pair<NUISystem::CComponent* const, long > >, less<NUISystem::CComponent* >, allocator<pair<NUISystem::CComponent* const, long > > >::insert_unique(_Rb_tree<NUISystem::CComponent*, pair<NUISystem::CComponent* const, long >, _Select1st<pair<NUISystem::CComponent* const, long > >, less<NUISystem::CComponent* >, allocator<pair<NUISystem::CComponent* const, long > > >::iterator, const pair<NUISystem::CComponent* const, long >&);
}
