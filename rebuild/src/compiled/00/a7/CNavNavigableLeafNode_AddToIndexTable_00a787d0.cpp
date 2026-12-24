// CNavNavigableLeafNode::AddToIndexTable(long& index, map<const CANavQuadTreeNode*, long>& table) const -- number a navigable leaf for saving: record this node under the next index
// Leaf: ?AddToIndexTable@CNavNavigableLeafNode@@MBEXAAJAAV?$map@PBVCANavQuadTreeNode@@JU?$less@PBVCANavQuadTreeNode@@@std@@V?$allocator@U?$pair@QBVCANavQuadTreeNode@@J@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A787D0, 44 bytes, thiscall, `ret 8`.
// Identity (proven): Ego_r.pdb ?AddToIndexTable@CNavNavigableLeafNode@@MBEXAAJAAV?$map@...@@Z (protected virtual const);
//   the leaf override of CANavQuadTreeNode slot 20 whose quad-tree version is the landed 0x00A789F0 (same tail).
// Callees: STLport _Rb_tree<...>::insert_unique(const value_type&) @ 0x00A819B0 (pair<iterator, bool> returned through the hidden pointer), as the
//   landed 0x00A789F0 calls it.
// Shape: `table.insert(std::make_pair(this, index)); ++index;` -- the make_pair temporary converted to value_type by the
//   pair template ctor (the landed 0x00A789F0 shape).
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#include "engine/CNavNavigableLeafNode.h"

void CNavNavigableLeafNode::AddToIndexTable(long& index, std::map<const CANavQuadTreeNode*, long>& table) const
{
    table.insert(std::make_pair(this, index));
    ++index;
}
