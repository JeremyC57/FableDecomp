// std::_Rb_tree<ETargetingType, std::pair<ETargetingType const, float>, std::_Select1st<std::pair<ETargetingType const, float>>, std::less<ETargetingType>, std::allocator<std::pair<ETargetingType const, float>>>::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, std::pair<ETargetingType const, float> const &, std::_Rb_tree_node_base *) -- STLport 4.6 _M_insert(x, y, v, w): create the node, hang it left or right of y (fixing leftmost/rightmost), _Rebalance, ++count
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045DC78, 136 bytes.
// Types: map<ETargetingType, float> proven (>=2 sources): 004510bf site owner:CTargetingDef::TargetingRanges; site:CTargetingDef::TargetingRanges(+0x74) | checks node0x18,cmps
// Model: STLport 4.6 _tree.c in stlport/fable_map.h (/Os TU, frame pointers; FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY); explicit instantiation emits the member as
//   its own COMDAT, as retail kept every used inline member (no /OPT:REF).
// Leaf: ?_M_insert@?$_Rb_tree@W4ETargetingType@@U?$pair@$$CBW4ETargetingType@@M@std@@U?$_Select1st@U?$pair@$$CBW4ETargetingType@@M@std@@@3@U?$less@W4ETargetingType@@@3@V?$allocator@U?$pair@$$CBW4ETargetingType@@M@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4ETargetingType@@M@std@@U?$_Nonconst_traits@U?$pair@$$CBW4ETargetingType@@M@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBW4ETargetingType@@M@2@0@Z
// Flags: /d2inlS20
// Inline-budget: /d2inlS20 -- STLport's inline _Construct (placement new of the pair copy) inside this unit's copy of _M_create_node: Fable.exe expands it
//   there (0x0045D901, 34 bytes; the copy is equal with the flag). Without the flag VC7.1 calls it and the copy has 32 bytes. The row's own 136 bytes are the same both ways.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#include "engine/ETargetingType.h"
namespace std {
template _Rb_tree<ETargetingType, pair<ETargetingType const, float >, _Select1st<pair<ETargetingType const, float > >, less<ETargetingType >, allocator<pair<ETargetingType const, float > > >::iterator _Rb_tree<ETargetingType, pair<ETargetingType const, float >, _Select1st<pair<ETargetingType const, float > >, less<ETargetingType >, allocator<pair<ETargetingType const, float > > >::_M_insert(_Rb_tree_node_base*, _Rb_tree_node_base*, const pair<ETargetingType const, float >&, _Rb_tree_node_base*);
}
