// std::_Rb_tree_base<pair<const EIdleStateGroup, long>, allocator<...> >::_Rb_tree_base(const allocator_type&) -- STLport 4.6 tree base
//   constructor: allocate the 0x18-byte header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBW4EIdleStateGroup@@J@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DBC16, thiscall `ret 4`, /Os (`and dword ptr [esi],0 ; push 18h ; call malloc`).
// Identity (agent DEF59, 2026-12-08): the only caller is the tree constructor 0x004DD501 (call at 0x004DD508; respelt in this run) of
//   map<EIdleStateGroup,long>. Was the made-up self Alloc_24ByteStruct_12 (bound ?ListNode_AllocateNode_004dd501@@YGXK@Z). The twin of
//   run cb's 0x004DBC63.
// Name: STLport 4.6 `_Rb_tree_base(const allocator_type& __a)`; a plain std:: spelling (agree_std, Q57-2).
// Callees: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, inlined).
// Model: the landed 0x005932EA form (explicit instantiation of the one member).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
enum EIdleStateGroup;
template std::_Rb_tree_base<std::pair<const EIdleStateGroup, long>, std::allocator<std::pair<const EIdleStateGroup, long> > >::_Rb_tree_base(
    const std::allocator<std::pair<const EIdleStateGroup, long> >&);
