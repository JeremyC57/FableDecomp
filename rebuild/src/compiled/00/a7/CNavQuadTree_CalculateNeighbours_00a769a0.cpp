// CNavQuadTree::CalculateNeighbours(vector<CANavQuadTreeNode*>&) const -- link the top-level grid of quad-tree nodes: each node computes its children's neighbours, then is joined to the node to its right (2) and the node above (1)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A769A0, 135 bytes (+ int3 padding; `ret 4`).
// Callees: __ftol2 @ 0x00BFEA70, the node's virtual slots 18 CalculateChildrenNeighbours (+0x48) and 17 SetUpNeighbours(long, CANavQuadTreeNode*) (+0x44).
// Layout = Ego_r.pdb CNavQuadTree: MapWidth +0x10 (the grid is MapWidth / 32 nodes wide; 0x0129DD98 = 0.03125f).
// Shape: the width is an unsigned long local (the `push ecx` frame word, used as the divisor from memory); STLport
//   `size()` is the pointer difference `sar 2` re-evaluated every iteration; `operator[]` is `*(begin() + n)`; VC strength-reduces
//   the `i - width - 1` index into the negated-width byte offset in ebp; the index is advanced right after the children call
//   (a `for` with `++i` in the header computes `i + 1` separately and indexes differently).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a769a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?CalculateNeighbours@CNavQuadTree@@ABEXAAV?$vector@PAVCANavQuadTreeNode@@V?$allocator@PAVCANavQuadTreeNode@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavQuadTree.h"

void CNavQuadTree::CalculateNeighbours(std::vector<CANavQuadTreeNode*>& nodes) const
{
    unsigned long width = static_cast<unsigned long>(MapWidth * 0.03125f);
    for (unsigned long i=0; i<nodes.size(); ) {
        CANavQuadTreeNode* node=nodes[i];
        node->CalculateChildrenNeighbours();
        ++i;
        if (i % width != 0)
            node->SetUpNeighbours(static_cast<ENavQuadTreeNeighbours>(2),nodes[i]);
        if (i>width)
            node->SetUpNeighbours(static_cast<ENavQuadTreeNeighbours>(1),nodes[i-width-1]);
    }
}
