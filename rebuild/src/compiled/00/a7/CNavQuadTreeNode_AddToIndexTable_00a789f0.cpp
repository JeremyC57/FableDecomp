// CNavQuadTreeNode::AddToIndexTable(long&, map<const CANavQuadTreeNode*, long>&) const -- number the quad tree for saving: recurse into every non-blocked child, then give this node the next index
// Leaf: ?AddToIndexTable@CNavQuadTreeNode@@MBEXAAJAAV?$map@PBVCANavQuadTreeNode@@JU?$less@PBVCANavQuadTreeNode@@@std@@V?$allocator@U?$pair@QBVCANavQuadTreeNode@@J@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A789F0, 146 bytes (+ int3 padding; `ret 8`). Vtable 0x0129DCD4 slot 20.
// Callees: each child's virtual slots 6 GetNodeType (+0x18; 2 = blocked) and 20 AddToIndexTable (+0x50), STLport
//   _Rb_tree<...>::insert_unique(const value_type&) @ 0x00A819B0 (pair<iterator, bool> returned through the hidden pointer).
// Shape: `insert(make_pair(this, index))`: the make_pair temporary converted to value_type through the pair template ctor
//   stores the index before the pushes and `this` after them (a direct value_type temporary stores both after them); the inline
//   map::insert forwards the hidden result pointer and the value pair to insert_unique;
//   the result is ignored; the counter is incremented in memory afterwards.
// Name: Ego_r.pdb and FableWin.pdb ?AddToIndexTable@CNavQuadTreeNode@@MBEXAAJAAV?$map@...@std@@@Z (protected; STLport `class map`). Was the
//   UBE / U?$map spelling of a row-local model (advisor kit r12: ported onto engine/CNavQuadTreeNode.h and stlport/fable_map.h).
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE_FRIENDNODE
#include "engine/CNavQuadTreeNode.h"

void CNavQuadTreeNode::AddToIndexTable(long& index, std::map<const CANavQuadTreeNode*, long>& table) const
{
    if (TLNode->GetNodeType() != NAV_NODE_BLOCKED)
        TLNode->AddToIndexTable(index, table);
    if (TRNode->GetNodeType() != NAV_NODE_BLOCKED)
        TRNode->AddToIndexTable(index, table);
    if (BLNode->GetNodeType() != NAV_NODE_BLOCKED)
        BLNode->AddToIndexTable(index, table);
    if (BRNode->GetNodeType() != NAV_NODE_BLOCKED)
        BRNode->AddToIndexTable(index, table);
    table.insert(std::make_pair(this, index));
    ++index;
}
