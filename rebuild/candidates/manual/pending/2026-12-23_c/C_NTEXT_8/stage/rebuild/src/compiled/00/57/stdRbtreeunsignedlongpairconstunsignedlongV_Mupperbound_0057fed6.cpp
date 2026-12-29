// std::_Rb_tree<void*, pair<void* const, float>, ...>::_M_upper_bound(void* const&) const -- first node whose key is greater than k
// Leaf: ?_M_upper_bound@?$_Rb_tree@PAXU?$pair@QAXM@std@@U?$_Select1st@U?$pair@QAXM@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXM@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@QAXM@std@@@2@ABQAX@Z
// Retail: Fable.exe @ 0x0057FED6, 37 bytes, `ret 4`. The catalog label UInt_RBTreeFindLess describes it; the STLport name is _M_upper_bound: start from the header
//   (+0x00 of the tree), walk from the root (_M_parent +0x04), go left (+0x08) while k < key (+0x10, unsigned compare), else right (+0x0C).
// Identity: map<void*, float>: equal_range 0x00580B2F calls it for that map (CTCHaste::Multipliers), and CTCBerserk::CleanupAbility 0x0078CD80 has it under this name; the second call stands at 0x005806B4,
//   beside one of the other bound 0x0057FEB1. Form: as row 0x005D8446, the same template function with another key.
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_map.h"
#pragma optimize("s", on)
typedef std::pair<void* const, float> CMapValue;
typedef std::_Rb_tree<void*, CMapValue, std::_Select1st<CMapValue>, std::less<void*>, std::allocator<CMapValue> > CMapTree;
template CMapTree::_Link_type CMapTree::_M_upper_bound(void* const&) const;
