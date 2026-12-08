// std::_Rb_tree_base<pair<const EIdleStateGroup, CAIStateGroupBase*>, allocator<...> >::_Rb_tree_base(const allocator_type&) -- STLport 4.6
//   tree base constructor: allocate the 0x18-byte header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DBC63, 22 bytes, thiscall `ret 4`, /Os (`and dword ptr [esi],0 ; push 18h ; call malloc`).
// Identity: the only caller is the tree constructor 0x004DD542 (respelt in this run) of map<EIdleStateGroup,CAIStateGroupBase*>
//   (CTCIdleScheduler::IdleStates). Was the made-up self Alloc_24ByteStruct_13 (bound ?ListNode_AllocateNode_004dd542@@YGXK@Z).
// Name: STLport 4.6 `_Rb_tree_base(const allocator_type& __a)`; a plain std:: spelling (agree_std, Q57-2).
// Callees: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, inlined).
// Model: the landed 0x005932EA form (explicit instantiation of the one member).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
enum EIdleStateGroup;
class CAIStateGroupBase;
template std::_Rb_tree_base<std::pair<const EIdleStateGroup, CAIStateGroupBase*>, std::allocator<std::pair<const EIdleStateGroup, CAIStateGroupBase*> > >::_Rb_tree_base(
    const std::allocator<std::pair<const EIdleStateGroup, CAIStateGroupBase*> >&);
