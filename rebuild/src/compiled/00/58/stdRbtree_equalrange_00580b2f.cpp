// std::_Rb_tree::equal_range(const key_type& k) -- (map<void*, float>) STLport equal_range: the [lower_bound(k), upper_bound(k)) iterator pair from the out-of-line node searches, returned through the hidden result
// Leaf: ?equal_range@?$_Rb_tree@PAXU?$pair@QAXM@std@@U?$_Select1st@U?$pair@QAXM@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXM@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@QAXM@std@@U?$_Nonconst_traits@U?$pair@QAXM@std@@@2@@std@@U12@@2@ABQAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00580B2F, 42 bytes, thiscall, `ret 8` (hidden result, key), returns the result.
// Identity: map<void*, float> -- proven; it is called by the tree's erase(const key&) 0x0058119B (`pair p = equal_range(k);
//   n = distance(p.first, p.second); erase(p.first, p.second)`), whose erase(first, last) 0x00580658 is this chunk's G014 row
//   (same tree, same TU; that row's NOTES entry carries the member evidence: its erase(const key&) 0x0058119B is the map erase that the landed CTCHaste::UnsetActionSpeedMultiplier(void*) 0x0058148D (Ego_r.pdb name) applies to this+0x18, Ego_r.pdb CTCHaste::Multipliers map<void*, float>).
// Label: the manifest's "operator()" is propagated across byte-identical bodies.
// Callees: _M_upper_bound(k) @ 0x0057FED6 (first: VC7.1 evaluates the pair constructor's arguments right to left; node in esi
//   -> second) and _M_lower_bound(k) @ 0x0057FEB1 (-> first), both `const`, node pointer in eax.
// Body: STLport 4.6 `pair<iterator, iterator> equal_range(const key_type& __x) { return pair<iterator, iterator>(
//   lower_bound(__x), upper_bound(__x)); }` with `lower_bound(k) = iterator(_M_lower_bound(k))` and the upper twin; the pair
//   has a user constructor, so it is returned through the hidden pointer.
// Shape: a size-optimised TU (the tree's functions sit back to back at odd addresses): `optimize("s", on)`.
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "stlport/fable_map.h"
#pragma optimize("s", on)
typedef std::pair<void* const, float> CTreeValue;
typedef std::_Rb_tree<void*, CTreeValue, std::_Select1st<CTreeValue>, std::less<void*>, std::allocator<CTreeValue> > CTree;
template std::pair<CTree::iterator, CTree::iterator> CTree::equal_range(void* const&);
