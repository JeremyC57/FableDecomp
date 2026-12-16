// std::_Rb_tree_long_COpinionDeedPtr::equal_range(const long& k) -- STLport equal_range on the deed-log map: pair(lower_bound(k), upper_bound(k)) through the hidden result
// Leaf: ?equal_range@?$_Rb_tree@JU?$pair@$$CBJPAVCOpinionDeed@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCOpinionDeed@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCOpinionDeed@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBJPAVCOpinionDeed@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJPAVCOpinionDeed@@@std@@@2@@std@@U12@@2@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C8350, length 83 bytes, thiscall `ret 8` (hidden result + key).
// Single caller 0x006C9233 inside 0x006C9220, which is STLport `_Rb_tree::erase(const key_type&)` (equal_range, then
// distance 0x006C51A0 and erase(first, last) 0x006C7DE0, both landed); that erase is reached from
// CTCHeroOpinionDeedLog::PostDeed (0x006C6CF2), so the tree is OpinionDeedMap, Ego_r.pdb
// `map<long, COpinionDeed*>` (`_Rb_tree<long, pair<const long, COpinionDeed*>, _Select1st, less<long>, allocator>`).
// The manifest label "BinaryTree_FindInsertionPoint" is descriptive and wrong.
// Layout: STLport tree {_M_header (alloc proxy) +0, _M_node_count +4}; node {colour, parent +4, left +8, right +0xC,
// key +0x10 (signed long: jge/jl)}.
// Shape: STLport 4.x verbatim: `return pair<iterator,iterator>(lower_bound(k), upper_bound(k));` -- VC evaluates the
// arguments right to left, so the upper_bound walk (k < key -> left) runs first into edi, the lower_bound walk
// (!(key < k) -> left) second into ecx. The iterator must be the STLport shape (an `_Rb_tree_base_iterator` base
// holding `_M_node`, user copy constructor `{ _M_node = it._M_node; }`): a plain one-member iterator with an
// implicit copy stores pair.second before pair.first.
// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced
//   by the unmodified stlport/fable_map.h (FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE, FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22); the row keeps its element types and instantiates the
//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).
//   Was ?equal_range@_Rb_tree_long_COpinionDeedPtr@std@@QAE?AUiterator_pair@12@ABJ@Z.
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_map.h"
class COpinionDeed;
typedef std::pair<const long, COpinionDeed*> V;
typedef std::_Rb_tree<long, V, std::_Select1st<V>, std::less<long>, std::allocator<V> > CPortTree;
template std::pair<CPortTree::iterator, CPortTree::iterator> CPortTree::equal_range(const long&);
