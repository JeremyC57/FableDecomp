// std::_Rb_tree<ETargetingType, std::pair<ETargetingType const, float>, std::_Select1st<std::pair<ETargetingType const, float>>, std::less<ETargetingType>, std::allocator<std::pair<ETargetingType const, float>>>::_M_copy(std::_Rb_tree_node<std::pair<ETargetingType const, float>> *, std::_Rb_tree_node<std::pair<ETargetingType const, float>> *) -- STLport 4.6 _M_copy(x, p): structural copy -- clone the top node, recurse right, walk the left spine iteratively
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045D871, 144 bytes.
// Types: map<ETargetingType, float> proven (>=2 sources): 004510bf site owner:CTargetingDef::TargetingRanges; site:CTargetingDef::TargetingRanges(+0x74) | checks node0x18,cmps
// Model: explicit instantiation of stlport/fable_map.h _M_copy (STLport 4.6 _M_clone_node + _M_copy text, FABLE_RETAIL_STLP_TREE_MCOPY_BODY), as in the
//   sister rows 0x0045C442, 0x00461533; retail kept every used inline member (no /OPT:REF). Was a private copy of the STLport classes in this file.
// Leaf: ?_M_copy@?$_Rb_tree@W4ETargetingType@@U?$pair@$$CBW4ETargetingType@@M@std@@U?$_Select1st@U?$pair@$$CBW4ETargetingType@@M@std@@@3@U?$less@W4ETargetingType@@@3@V?$allocator@U?$pair@$$CBW4ETargetingType@@M@std@@@3@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBW4ETargetingType@@M@std@@@2@PAU32@0@Z
// Flags: /d2inlS20
// Inline-budget: FABLE_FORCEINLINE _M_clone_node (FABLE_RETAIL_STLP_TREE_MCOPY_BODY) -- retail expands it at both clone sites (call _M_create_node, then the
//   colour / child stores in place).
// Inline-budget: /d2inlS20 -- STLport's _Construct inside _M_create_node 0x0045D901: retail expands it (the flag of the sister _M_create_node rows, e.g. 0x0045C4D2); the
//   leaf is unchanged. No optimize("y", off): under /Oy + optimize("s") VC7.1 gives this function its ebp frame by itself.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#include "stlport/fable_map.h"
#include "engine/ETargetingType.h"
namespace std {
template _Rb_tree_node<pair<ETargetingType const, float > >* _Rb_tree<ETargetingType, pair<ETargetingType const, float >, _Select1st<pair<ETargetingType const, float > >, less<ETargetingType >, allocator<pair<ETargetingType const, float > > >::_M_copy(_Rb_tree_node<pair<ETargetingType const, float > >*, _Rb_tree_node<pair<ETargetingType const, float > >*);
}
