// CANavQuadTreeNode::SaveToFile -- writes the node header (switchable flag, the caller's flag, Blocked, LeafNode, level, layer), its position relative to the origin and its table index.
// Leaf: ?SaveToFile@CANavQuadTreeNode@@MBEXAAVCAFile@@ABV?$map@PBVCANavQuadTreeNode@@JU?$less@PBVCANavQuadTreeNode@@@std@@V?$allocator@U?$pair@QBVCANavQuadTreeNode@@J@std@@@3@@std@@_NABVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A778D0, length 205 bytes (+ int3 padding), `ret 10h`.
// Callees: this's virtual slot 9 (+0x24), the file's virtual Write(const void*, long size, long) at +0x10 (eight times), the index map's
//   const find 0x00A7F830 (iterator by hidden pointer; node key +0x10, value +0x14).
// Shape: one-byte local for the switchable flag; the flag argument written from its own slot; the relative position a two-float local; the
//   find key (this) and the returned iterator take the dead argument slots. Retail re-reads the iterator from its slot only with BOTH the
//   find body visible and a named, copy-initialised iterator local.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_SAVETOFILE
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CANavQuadTreeNode.h"

void CANavQuadTreeNode::SaveToFile(CAFile& file, const std::map<const CANavQuadTreeNode*, long>& index_table, bool node_flag, const C2DVector& origin) const
{
    bool switchable = IsSwitchable();
    file.Write(&switchable, 1, 0);
    file.Write(&node_flag, 1, 0);
    file.Write(&Blocked, 1, 0);
    file.Write(&LeafNode, 1, 0);
    file.Write(&QuadTreeLevel, 1, 0);
    file.Write(&NavLayer, 1, 0);
    C2DVector pos = Position - origin;
    file.Write(&pos, sizeof(pos), 0);
    std::map<const CANavQuadTreeNode*, long>::const_iterator it = index_table.find(this);
    long index = it->second;
    file.Write(&index, sizeof(index), 0);
}
