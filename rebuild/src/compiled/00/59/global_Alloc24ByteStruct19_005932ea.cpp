// std::_Rb_tree_base<pair<const long, NUISystem::CComponent*>, allocator<...> >::_Rb_tree_base(const allocator_type&) -- STLport 4.6 tree
//   base constructor: allocate the 24-byte header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005932EA, 22 bytes, thiscall `ret 4`, /Os (`and dword ptr [esi],0 ; push 18h ; call malloc`).
// Identity: the only caller is the tree constructor 0x00593A9D (respelt in this run) of map<long,NUISystem::CComponent*> (CTCInventory's
//   ItemsMenuEntries / AssignedIcons); 24 bytes = _Rb_tree_node<pair<const long,CComponent*> > (colour, parent, left, right, pair).
// Name: STLport 4.6 `_Rb_tree_base(const allocator_type& __a) : _M_header(_STLP_CONVERT_ALLOCATOR(__a, _Node), (_Node*)0)
//   { _M_header._M_data = _M_header.allocate(1); }` (`_tree.h`); a plain std:: spelling (agree_std, Q57-2: no descriptive line). Was the
//   made-up free function ?Alloc_24ByteStruct_19@@YIPAPAXPAPAXPAX1@Z (catalog Alloc_24ByteStruct_19); 0x00593A9D bound it as the made-up
//   ?ListNode_AllocateNode_00593a9d@@YGXK@Z.
// Callees: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, inlined).
// Model: stlport/fable_map.h's STLport body (explicit instantiation of the one member).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
template std::_Rb_tree_base<std::pair<const long, NUISystem::CComponent*>, std::allocator<std::pair<const long, NUISystem::CComponent*> > >::_Rb_tree_base(
    const std::allocator<std::pair<const long, NUISystem::CComponent*> >&);
