// Leaf: ?InitialiseLines@CNavQuadTree@@ABEXAAV?$vector@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@V?$allocator@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@2@@std@@ABV?$vector@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@3@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CNAVQUADTREE_UPDATELINES
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR
#include "engine/CNavQuadTree.h"
#include "engine/C2DBoxI.h"

void CNavQuadTree::InitialiseLines(std::vector<std::list<C2DLineF> >& line_lists,
                                   const std::vector<C2DLineF>& lines) const
{
    const long boxes_wide = static_cast<long>(MapWidth / 8.0f);
    const long boxes_high = static_cast<long>(MapHeight / 8.0f);
    line_lists.resize(boxes_wide * boxes_high);
    UpdateLines(line_lists, lines, C2DBoxI(0, 0, boxes_wide, boxes_high));
}
