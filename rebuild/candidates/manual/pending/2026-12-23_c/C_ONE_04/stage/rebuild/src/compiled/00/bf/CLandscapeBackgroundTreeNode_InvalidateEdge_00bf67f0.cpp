// CLandscapeBackgroundTreeNode::InvalidateEdge(long x, long y, long length, LANDSCAPE_EDGE_STRIP_SIDE side) -- an edge that touches this node goes on to the sub node and marks the tesselation as out of date
// Leaf: ?InvalidateEdge@CLandscapeBackgroundTreeNode@@QAEXJJJW4LANDSCAPE_EDGE_STRIP_SIDE@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF67F0, 309 bytes.
// Callee: virtual slot 6 of the sub node, CLandscapeBackgroundSubNodeBase::InvalidateEdge. Name: Ego_r.pdb.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_GETEDGESTRIP
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_SLOTS_5_TO_8
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_INVALIDATEEDGE_ONE
#define FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS_ONE
#include "engine/CLandscapeBackgroundTreeNode.h"

void CLandscapeBackgroundTreeNode::InvalidateEdge(long x, long y, long length, LANDSCAPE_EDGE_STRIP_SIDE side)
{
    if (side == LANDSCAPE_EDGE_STRIP_SIDE_LEFT || side == LANDSCAPE_EDGE_STRIP_SIDE_RIGHT) {
        if (x < PeekWorldX() || x > Width + PeekWorldX())
            return;
        if (y + length <= PeekWorldY() || y >= Height + PeekWorldY())
            return;
        if (SubNode)
            SubNode->InvalidateEdge(x, y, length, side);
        TesselationValid = false;
    } else {
        if (y < PeekWorldY() || y > Height + PeekWorldY())
            return;
        if (x + length <= PeekWorldX() || x >= Width + PeekWorldX())
            return;
        if (SubNode)
            SubNode->InvalidateEdge(x, y, length, side);
        TesselationValid = false;
    }
}
