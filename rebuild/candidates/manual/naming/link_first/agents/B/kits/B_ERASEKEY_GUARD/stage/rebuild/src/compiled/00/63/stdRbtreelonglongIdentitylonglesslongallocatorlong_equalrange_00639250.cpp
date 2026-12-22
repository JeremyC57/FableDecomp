// std::_Rb_tree<long,long,_Identity<long>,less<long>,allocator<long> >::equal_range(const long& k) -- STLport equal_range for the thing-map manager's active game-map set: the lower and upper bound of k found by two root-to-leaf walks
// Leaf: ?equal_range@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@JU?$_Nonconst_traits@J@std@@@std@@U12@@2@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00639250, 81 bytes (+ int3 padding), `ret 8` (hidden pair<iterator,
// iterator> result, &k).
// Identity: the only caller is the tree's erase(const key_type&) 0x00639590 (equal_range, distance, erase(first, last)),
// which CThingMapManager calls at 0x00638308 as `ActiveGameMaps.erase(key)` on +0x20 = PDB CThingMapManager::ActiveGameMaps,
// a set<long> (the two 12-byte retail CArrays put it at +0x20, PDB +0x28); CTCVillage::RemoveCrime and
// CGameTimeManager::SetTimeAsStopped reach the same folded erase. The catalog label "RBTree_find_bounds" is descriptive.
// Callees: none.
// Shape: STLport 4.x `equal_range(k) { return pair<iterator, iterator>(lower_bound(k), upper_bound(k)); }` with both bound
// walks inlined: VC evaluates the pair arguments right to left, so the upper-bound walk (`k < key(x)`, result in edi) runs
// before the lower-bound walk (`!(key(x) < k)`, result in ecx); the header and the root are loaded once and shared. The
// iterator pair is stored straight into the hidden result.
// nfb21 (DEF69): ported from a row-local namespace std (whose one-parameter _Rb_tree_iterator<long> gave the self a spelling no caller binds) onto
//   stlport/fable_map.h: the header's equal_range under FABLE_RETAIL_STLP_TREE_ERASE_KEY, explicit instantiation of the one member. The self takes
//   the STLport 4.6 spelling its caller 0x00639590 already binds (_Rb_tree_iterator<long,_Nonconst_traits<long> >). Bytes unchanged.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED   // only equal_range is instantiated: no copy of erase(first, last)
#include "stlport/fable_map.h"

template std::pair<std::_Rb_tree_iterator<long, std::_Nonconst_traits<long> >, std::_Rb_tree_iterator<long, std::_Nonconst_traits<long> > > std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> >::equal_range(const long&);
