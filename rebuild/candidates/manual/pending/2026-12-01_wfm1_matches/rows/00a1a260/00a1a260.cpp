// Leaf: ?IsRouteClear@CNavigatorAStar@@ABE_NABVCNavWayPoint@@0_N@Z
// Flags:
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_INITIALISE
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C2DVECTOR_ISNONZERO_FORCEINLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_SMALLESTNODESIZE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#include "engine/CNavigatorExternalInterface.h"
#include <math.h>
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C2DLineF.h"
#include "engine/CANavQuadTreeNode.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavigatorManager.h"
#include "engine/CNavQuadTree.h"
#include "engine/C3DVector.h"
#include "engine/CNavigatorBase.h"

#include "engine/CNavigatorAStar.h"
#define min(a, b) (((a) < (b)) ? (a) : (b))

#define FABLE_RETAIL_NAV_ROUTE_SIGN_PASS30
#include "engine/GFAngles.h"

bool CNavigatorAStar::IsRouteClear(const CNavWayPoint& from, const CNavWayPoint& to, bool test_layers) const
{
    if (test_layers && from.NavLayer != to.NavLayer)
        return false;
    const CANavQuadTreeNode* from_node = NavigationManager.GetNodeAt(from.Position, from.NavLayer);
    const CANavQuadTreeNode* to_node = NavigationManager.GetNodeAt(to.Position, to.NavLayer);
    if (!from_node || !to_node)
        return false;
    if (!(from_node->IsNavigable() && to_node->IsNavigable()))
        return false;
    int best_cost = min(from_node->GetPreferabilityCost(), to_node->GetPreferabilityCost());
    if (IsEqual(from_node, to_node))
        return true;
    C2DVector direction = to.Position - from.Position;
    if (!direction.IsNonZero())
        return true;
    direction.Normalise();
    bool horizontal = false;
    bool vertical = false;
    if (fabs(direction.X) < DELTA_NOTIONAL_ZERO || fabs(fabs(direction.Y) - 1.0f) < DELTA_NOTIONAL_ZERO)
        vertical = true;
    if (fabs(direction.Y) < DELTA_NOTIONAL_ZERO || fabs(fabs(direction.X) - 1.0f) < DELTA_NOTIONAL_ZERO)
        horizontal = true;
    C2DVector normal(direction.Y, -direction.X);
    normal *= CNavQuadTree::GetSmallestNodeSize() * 0.45f;
    C2DVector start1 = from.Position + normal;
    C2DVector end1 = to.Position + normal;
    C2DVector start2 = from.Position - normal;
    C2DVector end2 = to.Position - normal;
    C2DVector start_pos;
    const CANavQuadTreeNode* current_node = NULL;
    long x_sign = GFGetSign(direction.X);
    long y_sign = GFGetSign(direction.Y);
    for (unsigned long c1 = 1; c1 <= 2; ++c1) {
        if (c1 == 0) {
            current_node = NavigationManager.GetNodeAt(from.Position, from.NavLayer);
            to_node = NavigationManager.GetNodeAt(to.Position, from.NavLayer);
            if (!current_node || !to_node || !current_node->IsNavigable() || !to_node->IsNavigable() ||
                current_node->GetPreferabilityCost() > best_cost || to_node->GetPreferabilityCost() > best_cost)
                return false;
            start_pos = from.Position;
        } else if (c1 == 1) {
            current_node = NavigationManager.GetNodeAt(start1, from.NavLayer);
            to_node = NavigationManager.GetNodeAt(end1, from.NavLayer);
            if (!current_node || !to_node || !current_node->IsNavigable() || !to_node->IsNavigable() ||
                current_node->GetPreferabilityCost() > best_cost || to_node->GetPreferabilityCost() > best_cost)
                return false;
            start_pos = start1;
        } else if (c1 == 2) {
            current_node = NavigationManager.GetNodeAt(start2, from.NavLayer);
            to_node = NavigationManager.GetNodeAt(end2, from.NavLayer);
            if (!current_node || !to_node || !current_node->IsNavigable() || !to_node->IsNavigable() ||
                current_node->GetPreferabilityCost() > best_cost || to_node->GetPreferabilityCost() > best_cost)
                return false;
            start_pos = start2;
        }
        while (!IsEqual(current_node, to_node)) {
            if (!current_node || !current_node->IsNavigable() || current_node->GetPreferabilityCost() > best_cost)
                return false;
            float vert_edge = current_node->GetSize() * x_sign * 0.5f + current_node->GetPosition().X;
            float hori_edge = current_node->GetSize() * y_sign * 0.5f + current_node->GetPosition().Y;
            C2DVector new_point;
            if (!vertical) {
                float lambda = (vert_edge - start_pos.X) / direction.X;
                float y = lambda * direction.Y + start_pos.Y;
                new_point.Initialise(vert_edge, y);
            }
            if (!horizontal) {
                float lambda = (hori_edge - start_pos.Y) / direction.Y;
                float x = lambda * direction.X + start_pos.X;
                C2DVector potential_point(x, hori_edge);
                if (vertical || GFGet2DDistanceSquared(start_pos,potential_point) < GFGet2DDistanceSquared(start_pos,new_point))
                    new_point = potential_point;
            }
            new_point += direction * CNavQuadTree::GetSmallestNodeSize() * 0.125f;
            const CANavQuadTreeNode* old_node = current_node;
            current_node = NavigationManager.GetNodeAt(new_point, from.NavLayer);
            if (IsEqual(current_node, old_node))
                return false;
        }
    }
    return true;
}

