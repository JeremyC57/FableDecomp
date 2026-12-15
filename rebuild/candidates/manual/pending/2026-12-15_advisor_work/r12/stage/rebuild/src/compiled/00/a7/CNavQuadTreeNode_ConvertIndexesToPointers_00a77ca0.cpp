// CNavQuadTreeNode::ConvertIndexesToPointers(const map<long, CANavQuadTreeNode*>&) -- after loading, the four child slots hold node indexes: look each up in the index table, store the node pointer, then recurse into the four children
// Leaf: ?ConvertIndexesToPointers@CNavQuadTreeNode@@MAEXABV?$map@JPAVCANavQuadTreeNode@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJPAVCANavQuadTreeNode@@@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A77CA0, 187 bytes (+ int3 padding; `ret 4`). Virtual slot 22 (+0x58).
// Callees: the map's _Rb_tree::find(const long&) @ 0x00A7F880 (out of line under the inline map::find wrapper, iterator returned through the hidden
//   pointer; landed as the placeholder CRetailTree_longkey::find), each child's ConvertIndexesToPointers (slot 22, +0x58).
// Layout = engine/CNavQuadTreeNode.h: TLNode +0x10, TRNode +0x14, BLNode +0x18, BRNode +0x1c (the CANavQuadTreeNode base is
//   0x10 bytes with its vptr); a map node keeps its key at +0x10 and the mapped pointer at +0x14.
// Shape: each index is copied into a long local (the key reference) and the iterator lands in a frame slot VC alternates with
//   the dead table-argument slot; `->second` is read without an end() test.
// Name: Ego_r.pdb and FableWin.pdb ?ConvertIndexesToPointers@CNavQuadTreeNode@@MAEXABV?$map@JPAVCANavQuadTreeNode@@...@std@@@Z (protected, the
//   table by const reference: ABV). Was ...@@UAEXAAV?$map@... on a row-local model (advisor kit r12: ported onto engine/CNavQuadTreeNode.h and
//   stlport/fable_map.h; the const find is the STLport 4.6 member template, called out of line: FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE).
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE_FRIENDNODE
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
#include "engine/CNavQuadTreeNode.h"

void CNavQuadTreeNode::ConvertIndexesToPointers(const std::map<long, CANavQuadTreeNode*>& table)
{
    TLNode = table.find((long)TLNode)->second;
    TRNode = table.find((long)TRNode)->second;
    BLNode = table.find((long)BLNode)->second;
    BRNode = table.find((long)BRNode)->second;
    TLNode->ConvertIndexesToPointers(table);
    TRNode->ConvertIndexesToPointers(table);
    BLNode->ConvertIndexesToPointers(table);
    BRNode->ConvertIndexesToPointers(table);
}
