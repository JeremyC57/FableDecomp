// 00a475c0 CNavigatorBase::FindNearestNavigableNode
// Flags: default
// Leaf: ?FindNearestNavigableNode@CNavigatorBase@@IBEPBVCANavQuadTreeNode@@PBV2@0ABVC3DVector@@MPBVCNavigatorManager@@@Z
#define FABLE_RETAIL_C2DVECTOR_ISNONZERO
#define FABLE_RETAIL_C2DVECTOR_ISNONZERO_DIRECT
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_SMALLESTNODESIZE
#define FABLE_RETAIL_CNAVREGION_ISCONNECTED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_CNAVIGATORMANAGER_SAMEMAP
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C3DVECTOR_ADD2D
#define FABLE_RETAIL_C3DVECTOR_ADD2D_DIRECT
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CNavigatorManager.h"
#include "engine/CNavigatorBase.h"
#include "engine/CNavQuadTree.h"
#include "engine/CNavRegion.h"

const CANavQuadTreeNode* CNavigatorBase::FindNearestNavigableNode(
    const CANavQuadTreeNode* start_node, const CANavQuadTreeNode* blocked_node,
    const C3DVector& dest_pos, float proximity, const CNavigatorManager* nav_manager) const
{
    const CANavQuadTreeNode* best_node = 0;
    const float smallest_node_size = CNavQuadTree::GetSmallestNodeSize();
    const float half_blocked_node_size = blocked_node->GetSize() * 0.5f;
    float edge_distance = half_blocked_node_size + smallest_node_size * 0.5f;
    bool test_region = start_node && start_node->GetRegionID();
    C2DVector start_pos(start_node ? start_node->GetPosition() : C2DVector(dest_pos));
    C2DVector blocked_pos(blocked_node->GetPosition());
    long blocked_nav_layer = blocked_node->GetNavLayer();
    for (float x = blocked_pos.X - edge_distance; x <= blocked_pos.X + edge_distance; x += smallest_node_size) {
        for (long c1 = -1; c1 <= 1; c1 += 2) {
            C2DVector attempted_pos(x, blocked_pos.Y + c1 * edge_distance);
            if (nav_manager->IsInSameMap(blocked_pos, attempted_pos)) {
                const CANavQuadTreeNode* node = nav_manager->GetNodeAt(attempted_pos, blocked_nav_layer);
                if (node && node->IsNavigable() &&
                    (!test_region || node->GetRegion()->IsConnectedToRegion(*start_node->GetRegion()))) {
                    if (!best_node || (best_node != node &&
                        GFGet2DDistanceSquared(node->GetPosition(), dest_pos) <
                        GFGet2DDistanceSquared(best_node->GetPosition(), dest_pos)))
                        best_node = node;
                }
            }
        }
    }
    for (float y = blocked_pos.Y - half_blocked_node_size + smallest_node_size * 0.5f; y < blocked_pos.Y + edge_distance; y += smallest_node_size) {
        for (long c1 = -1; c1 <= 1; c1 += 2) {
            C2DVector attempted_pos(blocked_pos.X + c1 * edge_distance, y);
            if (nav_manager->IsInSameMap(blocked_pos, attempted_pos)) {
                const CANavQuadTreeNode* node = nav_manager->GetNodeAt(attempted_pos, blocked_nav_layer);
                if (node && node->IsNavigable() &&
                    (!test_region || node->GetRegion()->IsConnectedToRegion(*start_node->GetRegion()))) {
                    if (!best_node || (best_node != node &&
                        GFGet2DDistanceSquared(node->GetPosition(), dest_pos) <
                        GFGet2DDistanceSquared(best_node->GetPosition(), dest_pos)))
                        best_node = node;
                }
            }
        }
    }
    if (best_node)
        return best_node;

    C2DVector vec_from_dest_to_start = start_pos - C2DVector(dest_pos);
    if (vec_from_dest_to_start.IsNonZero()) {
        vec_from_dest_to_start.Normalise();
        float sample_step = smallest_node_size;
        for (float sample_offset = sample_step; sample_offset < proximity;
             sample_step *= 1.5f, sample_offset += sample_step) {
            const CANavQuadTreeNode* possible_node = nav_manager->GetNodeAt(
                dest_pos + vec_from_dest_to_start * sample_offset, blocked_nav_layer);
            if (possible_node && possible_node->IsNavigable() &&
                nav_manager->IsInSameMap(blocked_pos, possible_node->GetPosition()) &&
                (!test_region || possible_node->GetRegion()->IsConnectedToRegion(*start_node->GetRegion())))
                return possible_node;
        }
        const CANavQuadTreeNode* possible_node = nav_manager->GetNodeAt(
            dest_pos + vec_from_dest_to_start * proximity, blocked_nav_layer);
        if (possible_node && possible_node->IsNavigable() &&
            nav_manager->IsInSameMap(blocked_pos, possible_node->GetPosition()) &&
            (!test_region || possible_node->GetRegion()->IsConnectedToRegion(*start_node->GetRegion())))
            return possible_node;
    }

    C2DVector poss_pos_at_start;
    if (start_node && start_node->IsNavigable() &&
        IsAnyPartOfNodeWithinDistOfPos(start_node, proximity, dest_pos, poss_pos_at_start) &&
        nav_manager->IsInSameMap(blocked_pos, poss_pos_at_start))
        return start_node;

    edge_distance = half_blocked_node_size + smallest_node_size * 1.5f;
    for (long c1 = -1; c1 <= 1; c1 += 2) {
        C2DVector attempted_pos(blocked_pos.X, blocked_pos.Y + c1 * edge_distance);
        if (nav_manager->IsInSameMap(blocked_pos, attempted_pos)) {
            const CANavQuadTreeNode* node = nav_manager->GetNodeAt(attempted_pos, blocked_nav_layer);
            if (node && node->IsNavigable() &&
                (!test_region || node->GetRegion()->IsConnectedToRegion(*start_node->GetRegion()))) {
                if (!best_node || (best_node != node &&
                    GFGet2DDistanceSquared(node->GetPosition(), dest_pos) <
                    GFGet2DDistanceSquared(best_node->GetPosition(), dest_pos)))
                    best_node = node;
            }
        }
        attempted_pos = C2DVector(blocked_pos.X + c1 * edge_distance, blocked_pos.Y);
        if (nav_manager->IsInSameMap(blocked_pos, attempted_pos)) {
            const CANavQuadTreeNode* node = nav_manager->GetNodeAt(attempted_pos, blocked_nav_layer);
            if (node && node->IsNavigable() &&
                (!test_region || node->GetRegion()->IsConnectedToRegion(*start_node->GetRegion()))) {
                if (!best_node || (best_node != node &&
                    GFGet2DDistanceSquared(node->GetPosition(), dest_pos) <
                    GFGet2DDistanceSquared(best_node->GetPosition(), dest_pos)))
                    best_node = node;
            }
        }
    }
    if (best_node)
        return best_node;
    return 0;
}