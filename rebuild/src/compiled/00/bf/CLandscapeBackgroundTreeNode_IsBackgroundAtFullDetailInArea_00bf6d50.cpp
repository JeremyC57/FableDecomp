// CLandscapeBackgroundTreeNode::IsBackgroundAtFullDetailInArea -- native landscape tree operation
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Native projection: donor Tree data shifts -8, native sizeof e8, proven BF6E20.
// Actual donor headers retained; native Movable/SubNode methods preserve genuine virtual member ABI.
// Leaf: ?IsBackgroundAtFullDetailInArea@CLandscapeBackgroundTreeNode@@QAE_NJJJJ@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_GETEDGESTRIP
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_ISATFULLDETAIL
#include "engine/CLandscapeBackgroundTreeNode.h"

bool CLandscapeBackgroundTreeNode::IsBackgroundAtFullDetailInArea(long x, long y, long width, long height)
{
    if (x >= MapX + Width || y >= MapY + Height || x + width <= MapX || y + height <= MapY)
        return true;
    if (!AsyncLoadTask) {
        CLandscapeBackgroundPatch* patch = GetPatch();
        if (patch)
            return patch->LODBand == 1 ? true : false;
        CLandscapeBackgroundSubNodeSplitBranch* split = GetSplitBranch();
        if (split) {
            if (!split->LeftBranch.IsBackgroundAtFullDetailInArea(x, y, width, height))
                return false;
            return split->RightBranch.IsBackgroundAtFullDetailInArea(x, y, width, height);
        }
    }
    return false;
}
