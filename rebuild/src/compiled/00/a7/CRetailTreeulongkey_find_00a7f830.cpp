// std::_Rb_tree::find(const _KT& k) const -- map<const CANavQuadTreeNode*, long> lookup (STLport 4.6, the const overload): lower-bound walk from the root, end() unless the found node's key equals k
// Leaf: ??$find@PBVCANavQuadTreeNode@@@?$_Rb_tree@PBVCANavQuadTreeNode@@U?$pair@QBVCANavQuadTreeNode@@J@std@@U?$_Select1st@U?$pair@QBVCANavQuadTreeNode@@J@std@@@3@U?$less@PBVCANavQuadTreeNode@@@3@V?$allocator@U?$pair@QBVCANavQuadTreeNode@@J@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@QBVCANavQuadTreeNode@@J@std@@U?$_Const_traits@U?$pair@QBVCANavQuadTreeNode@@J@std@@@2@@1@ABQBVCANavQuadTreeNode@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7F830, thiscall, `ret 8` (hidden iterator result + key reference); keys compare unsigned (`jb` / `jae`: pointers).
// Identity: its caller CANavQuadTreeNode::SaveToFile 0x00A778D0 takes map<const CANavQuadTreeNode*, long> (both PDBs); one of 12 byte-identical
//   bodies, was ?find@CRetailTree_ulongkey@@... (descriptive). Explicit instantiation of the shared stlport/fable_map.h find, _M_find inlined.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
class CANavQuadTreeNode;
namespace std {
typedef _Rb_tree<const CANavQuadTreeNode*, pair<const CANavQuadTreeNode* const, long>, _Select1st<pair<const CANavQuadTreeNode* const, long> >, less<const CANavQuadTreeNode*>, allocator<pair<const CANavQuadTreeNode* const, long> > > CNodeIndexTree;
template CNodeIndexTree::const_iterator CNodeIndexTree::find<const CANavQuadTreeNode*>(const CANavQuadTreeNode* const&) const;
}
