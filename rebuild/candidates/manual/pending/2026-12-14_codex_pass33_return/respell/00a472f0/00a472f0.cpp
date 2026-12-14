// Leaf: ?GetNextNeighbour@CNavigatorBase@@UAEPBVCANavQuadTreeNode@@ABV2@PBV2@ABVC2DVector@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
#include <stdio.h>
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_AREA_OUTOFLINE
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_GETBLOCKEDNODE
#define FABLE_RETAIL_CNAVQUADTREE_SMALLESTNODESIZE
#define FABLE_RETAIL_CNAVQUADTREE_SETBLOCKEDNODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE_COPY
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_NAV_WIDTH_PASS30
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavigatorManager.h"
#include "engine/CNavQuadTree.h"
#include <math.h>
#pragma intrinsic(fabs)
#include "engine/GFDebugPDynamicCast.h"
#include "stlport/fable_algorithm.h"

#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVIGATORBASE
#include "engine/CNavigatorBase.h"
extern const float DELTA_NOTIONAL_ZERO;
const CANavQuadTreeNode* CNavigatorBase::GetNextNeighbour(const CANavQuadTreeNode& node, const CANavQuadTreeNode* prev, const C2DVector& start)
{
    float halfSize = node.GetSize() * 0.5f;
    float step = CNavQuadTree::GetSmallestNodeSize() * 0.5f;
    C2DVector centre = node.GetPosition();
    C2DVector pos;
    if (prev == 0) {
        pos = centre;
        pos.X += step - halfSize;
        pos.Y = pos.Y + step + halfSize;
    } else {
        pos = prev->GetPosition();
        float prevHalf = prev->GetSize() * 0.5f;
        if (pos.Y - prevHalf >= centre.Y + halfSize) {
            if (prevHalf + pos.X > centre.X + halfSize) {
                pos.X = centre.X + step + halfSize;
                pos.Y = centre.Y + halfSize - step;
            } else {
                pos += C2DVector(prevHalf + step, step - prevHalf);
            }
        } else if (pos.X - prevHalf >= centre.X + halfSize) {
            if (pos.Y - prevHalf < centre.Y - halfSize) {
                pos.X = centre.X + halfSize - step;
                pos.Y = centre.Y - (step + halfSize);
            } else {
                pos += C2DVector(step - prevHalf, -(prevHalf + step));
            }
        } else if (prevHalf + pos.Y <= centre.Y - halfSize) {
            if (pos.X - prevHalf < centre.X - halfSize) {
                pos.X = centre.X - (step + halfSize);
                pos.Y = centre.Y + step - halfSize;
            } else {
                pos += C2DVector(-(prevHalf + step), prevHalf - step);
            }
        } else if (prevHalf + pos.X <= centre.X - halfSize) {
            if (prevHalf + pos.Y > centre.Y + halfSize) {
                pos.X = centre.X + step - halfSize;
                pos.Y = centre.Y + step + halfSize;
            } else {
                pos += C2DVector(prevHalf - step, prevHalf + step);
            }
        }
    }
    const CANavQuadTreeNode* found = NavigationManager.GetNodeAt(pos, node.NavLayer);
    if (found == 0) {
        found = CNavQuadTree::GetBlockedNode();
        CNavQuadTree::SetBlockedNode(pos.X, pos.Y, node.NavLayer, 6);
    }
    if (prev != 0 && fabs(found->Position.X - start.X) <= DELTA_NOTIONAL_ZERO &&
        fabs(found->Position.Y - start.Y) <= DELTA_NOTIONAL_ZERO)
        return 0;
    return found;
}