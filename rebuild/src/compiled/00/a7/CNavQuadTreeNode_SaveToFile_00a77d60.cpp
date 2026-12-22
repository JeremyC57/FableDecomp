// CNavQuadTreeNode::SaveToFile(CAFile& file, const map<const CANavQuadTreeNode*, long>& nodeIndices, bool flag, const C2DVector& position) const -- the base node's save, then the indices of the four children (TL, TR, BL, BR) looked up in the node map and written as longs, then each child saves itself
// Leaf: ?SaveToFile@CNavQuadTreeNode@@MBEXAAVCAFile@@ABV?$map@PBVCANavQuadTreeNode@@JU?$less@PBVCANavQuadTreeNode@@@std@@V?$allocator@U?$pair@QBVCANavQuadTreeNode@@J@std@@@3@@std@@_NABVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A77D60, 284 bytes (+ int3 padding), `ret 10h`.
// Callees: CANavQuadTreeNode::SaveToFile 0x00A778D0 (qualified base call), the map's const find(const key&) 0x00A7F830
//   (iterator by hidden pointer; node value at +0x10, the long index at +0x14), CAFile slot 4 Write(const void*, size,
//   bool) (+0x10), the children's virtual SaveToFile (slot 21, +0x54).
// Layout: engine/CNavQuadTreeNode.h (Ego_r.pdb, 0x20): TLNode +0x10, TRNode +0x14, BLNode +0x18, BRNode +0x1c; the
//   base CANavQuadTreeNode is 0x10 (vptr, Position, QuadTreeLevel, NavLayer, LeafNode, Blocked). Modelled locally: the
//   header is a flat record without the polymorphic base.
// Shape: four sibling blocks, each with a named find iterator (re-read from its frame slot) and the index local, then
//   four explicit child saves; four explicit find/Write statements and four explicit child saves; the find key binds to the child member
//   itself, so VC keeps the member addresses (spilled into the dead argument slots) for the second run.
// Model: the shared headers; map and tree find as in the landed base body 0x00A778D0; parameter names of that row.
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_FRIENDNODE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CNavQuadTreeNode.h"

void CNavQuadTreeNode::SaveToFile(CAFile& file, const std::map<const CANavQuadTreeNode*, long>& index_table, bool node_flag, const C2DVector& origin) const
{
    CANavQuadTreeNode::SaveToFile(file, index_table, node_flag, origin);
    long index;
    {
        std::map<const CANavQuadTreeNode*, long>::const_iterator it = index_table.find(TLNode);
        index = it->second;
        file.Write(&index, 4, 0);
    }
    {
        std::map<const CANavQuadTreeNode*, long>::const_iterator it = index_table.find(TRNode);
        index = it->second;
        file.Write(&index, 4, 0);
    }
    {
        std::map<const CANavQuadTreeNode*, long>::const_iterator it = index_table.find(BLNode);
        index = it->second;
        file.Write(&index, 4, 0);
    }
    {
        std::map<const CANavQuadTreeNode*, long>::const_iterator it = index_table.find(BRNode);
        index = it->second;
        file.Write(&index, 4, 0);
    }
    TLNode->SaveToFile(file, index_table, false, origin);
    TRNode->SaveToFile(file, index_table, false, origin);
    BLNode->SaveToFile(file, index_table, false, origin);
    BRNode->SaveToFile(file, index_table, false, origin);
}
