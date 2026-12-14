// Flags: /O2 /Oy /W3
// Leaf: ?GetNextNeighbour@CNavigatorManager@@QAEPBVCANavQuadTreeNode@@ABV2@PBV2@ABVC2DVector@@PA_N@Z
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

const CANavQuadTreeNode* CNavigatorManager::GetNextNeighbour(const CANavQuadTreeNode& node, const CANavQuadTreeNode* previous,
                                                             const C2DVector& position, bool* blocked)
{
    float halfSize = node.GetSize() * 0.5f;
    float halfSmallest = CNavQuadTree::GetSmallestNodeSize() * 0.5f;
    C2DVector nodePos = node.Position;
    C2DVector testPos;
    if (previous == 0) {
        testPos = nodePos;
        testPos.X += halfSmallest - halfSize;
        testPos.Y = testPos.Y + halfSmallest + halfSize;
    } else {
        testPos = previous->Position;
        float prevHalf = previous->GetSize() * 0.5f;
        if (testPos.Y - prevHalf >= nodePos.Y + halfSize) {
            if (prevHalf + testPos.X > nodePos.X + halfSize) {
                testPos.X = nodePos.X + halfSmallest + halfSize;
                testPos.Y = nodePos.Y + halfSize - halfSmallest;
            } else
                testPos += C2DVector(prevHalf + halfSmallest, halfSmallest - prevHalf);
        } else if (testPos.X - prevHalf >= nodePos.X + halfSize) {
            if (testPos.Y - prevHalf < nodePos.Y - halfSize) {
                testPos.X = nodePos.X + halfSize - halfSmallest;
                testPos.Y = nodePos.Y - (halfSmallest + halfSize);
            } else
                testPos += C2DVector(halfSmallest - prevHalf, -(prevHalf + halfSmallest));
        } else if (prevHalf + testPos.Y <= nodePos.Y - halfSize) {
            if (testPos.X - prevHalf < nodePos.X - halfSize) {
                testPos.X = nodePos.X - (halfSmallest + halfSize);
                testPos.Y = nodePos.Y + halfSmallest - halfSize;
            } else
                testPos += C2DVector(-(prevHalf + halfSmallest), prevHalf - halfSmallest);
        } else if (prevHalf + testPos.X <= nodePos.X - halfSize) {
            if (prevHalf + testPos.Y > nodePos.Y + halfSize) {
                testPos.X = nodePos.X + halfSmallest - halfSize;
                testPos.Y = nodePos.Y + halfSmallest + halfSize;
            } else
                testPos += C2DVector(prevHalf - halfSmallest, prevHalf + halfSmallest);
        }
    }
    const CANavQuadTreeNode* next = GetNodeAt(testPos, node.NavLayer);
    if (next == 0) {
        next = CNavQuadTree::GetBlockedNode();
        CNavQuadTree::SetBlockedNode(testPos.X, testPos.Y, node.NavLayer, 6);
        if (blocked)
            *blocked = true;
    } else if (blocked)
        *blocked = false;
    if (previous && fabs(next->Position.X - position.X) <= 0.0001f && fabs(next->Position.Y - position.Y) <= 0.0001f)
        return 0;
    return next;
}

