// Leaf: ?GetNextNeighbour@CNavigatorManager@@QAEPBVCANavQuadTreeNode@@ABV2@PBV2@ABVC2DVector@@PA_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CNAVIGATORMANAGER_NEIGHBOUR_INLINE_PASS33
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
#include "engine/CNavQuadTree.h"
#include <math.h>
#pragma intrinsic(fabs)
#include "engine/GFDebugPDynamicCast.h"
#include "stlport/fable_algorithm.h"

#include "engine/CNavigatorManager.h"

namespace {
// Fidelity: scaffolding, not retail. Public member address, nf88 form.
typedef const CANavQuadTreeNode* (CNavigatorManager::*NeighbourQuery)(
    const CANavQuadTreeNode&, const CANavQuadTreeNode*, const C2DVector&, bool*);
NeighbourQuery NeighbourAddress() { return &CNavigatorManager::GetNextNeighbour; }
}
