// CNavQuadTreeNode::GoToHigherDetail(const vector<C2DBoxF>& detailed_areas) const -- whether any corner of this node's square (centre Position, side from the per-level size table) lies inside one of the high-detail areas
// Leaf: ?GoToHigherDetail@CNavQuadTreeNode@@IBE_NABV?$vector@VC2DBoxF@@V?$allocator@VC2DBoxF@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A76640, 289 bytes (+ int3 padding), `ret 4`; 8-aligned frame.
// Callees: C2DBoxF::ContainsPoint(const C2DVector&) 0x00535CD0 (out of line for the last two
//   corners; the first two tests are expanded in place).
// Globals: the per-level node size table 0x0129DCAC (float[]), the 0.5f literal.
// Names: Ego_r.pdb / FableWin.pdb ?GoToHigherDetail@CNavQuadTreeNode@@IBE_NABV?$vector@VC2DBoxF@@V?$allocator@VC2DBoxF@@@std@@@std@@@Z
//   (protected, const, `const std::vector<C2DBoxF>&`).
// Shape: an early empty-range return (both ends loaded first, the end kept in a register), then the node box before the loop; the
//   four corner tests are one `||` chain: the first two expanded in place, the last two through the out-of-line ContainsPoint with
//   C2DVector temporaries (8-byte locals, hence the aligned frame).
// Header port (wfm4 NAVQT, 2026-12-02): the row-local C2DVector / C2DBoxF / CANavQuadTreeNode / CNavQuadTreeNode models and the
//   `struct C2DBoxFVector` stand-in (self `?GoToHigherDetail@CNavQuadTreeNode@@QBE_NABUC2DBoxFVector@@@Z`, in no PDB) are gone: the
//   row compiles on engine/CNavQuadTreeNode.h, whose protected declaration gives the PDB self that CNavQuadTreeNode::Initialise
//   0x00A79B30 calls. The node box is the header's inline GetAreaCovering (GetSize under the landed g_QuadTreeLevelSizes spelling,
//   FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES, ruling R-WFM4-3).
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE_GETLEAF_PASS26
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CNAVQUADTREENODE_RTTI_DECLS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CNavQuadTreeNode.h"

bool CNavQuadTreeNode::GoToHigherDetail(const std::vector<C2DBoxF>& detailed_areas) const
{
    std::vector<C2DBoxF>::const_iterator area = detailed_areas.begin();
    std::vector<C2DBoxF>::const_iterator end = detailed_areas.end();
    if (area == end)
        return false;
    C2DBoxF box = GetAreaCovering();
    for (; area != end; ++area) {
        if ((box.TLX >= area->TLX && box.TLX < area->BRX && box.TLY >= area->TLY && box.TLY < area->BRY)
            || (box.BRX >= area->TLX && box.BRX < area->BRX && box.TLY >= area->TLY && box.TLY < area->BRY)
            || area->ContainsPoint(C2DVector(box.TLX, box.BRY)) || area->ContainsPoint(C2DVector(box.BRX, box.BRY)))
            return true;
    }
    return false;
}
