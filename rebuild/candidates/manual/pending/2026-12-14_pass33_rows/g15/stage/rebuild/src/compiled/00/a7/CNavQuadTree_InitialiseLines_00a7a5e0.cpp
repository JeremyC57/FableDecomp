// Leaf: ?InitialiseLines@CNavQuadTree@@ABEXAAV?$vector@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@V?$allocator@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@2@@std@@ABV?$vector@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@3@@Z
// CNavQuadTree::InitialiseLines(vector<list<C2DLineF> >& line_lists, const vector<C2DLineF>& lines) const -- size the per-tree line lists
//   to the map's tree grid (MapWidth / MapHeight at 0.125 trees per metre) and file every line into them over the whole grid.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7A5E0, 102 bytes, thiscall `ret 8`: two `fld [esi+10h|14h] ; fmul 0.125f (0x0123095C) ; call
//   __ftol2`, vector<list<C2DLineF> >::resize(size_type) 0x00A85240 out of line, then UpdateLines 0x00A781A0 on the C2DBoxI (0, 0, wide,
//   high) built in the frame.
// Identity: Ego_r.pdb / FableWin.pdb ?InitialiseLines@CNavQuadTree@@ABEXAAV?$vector@...@Z (private const), declared in engine/CNavQuadTree.h
//   (FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30); its caller is CNavQuadTree::Initialise 0x00A7A8D0.
// Census fix (2026-12-14): the catalog entry was indented 6/10 spaces, so every regex reader of build_candidates.ps1 merged it into
//   0x00A77480's block and the row was never graded; it was written on a row-local model (candidates/nav_quad_tree_initialise_lines_compiled.h,
//   a vector adapter and the constant as a DAT_ global). Re-authored on the shared headers.
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CNAVQUADTREE_UPDATELINES
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "engine/CNavQuadTree.h"
#include "engine/C2DBoxI.h"

void CNavQuadTree::InitialiseLines(std::vector<std::list<C2DLineF> >& line_lists, const std::vector<C2DLineF>& lines) const
{
    long trees_wide = (long)(MapWidth * 0.125f);
    long trees_high = (long)(MapHeight * 0.125f);
    line_lists.resize(trees_wide * trees_high);
    C2DBoxI update_area;
    update_area.TLX = 0;
    update_area.TLY = 0;
    update_area.BRX = trees_wide;
    update_area.BRY = trees_high;
    UpdateLines(line_lists, lines, update_area);
}
