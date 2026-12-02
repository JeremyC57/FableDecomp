// Leaf: ?CalculateNavigableWidthOfLine@CNavigatorAStar@@QAEXABVCNavWayPoint@@0AAM1_N@Z
// Flags: /Gr
#define FABLE_RETAIL_NAV_WIDTH_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_NAV_NODETYPE_ORIGINAL_POLYMORPHISM_PASS23
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_NAV_WIDTH_NODE_DTOR_PASS30
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CNAVIGATORASTAR_MOVETOWARD_PASS26
#define FABLE_RETAIL_C2DLINEF_SQUAREDDIST
#define FABLE_RETAIL_CANAVQUADTREENODE_AREA_OUTOFLINE
#define FABLE_RETAIL_CSTEERINGAGENT_ACCESSORS
#define FABLE_RETAIL_C2DVECTOR_EQUAL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MULTIMAP_BEGIN_END
#define FABLE_RETAIL_STLP_TREE_INSERT_EQUAL_BODY
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ITERATOR_TRAITS
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_IF
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK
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
#include "engine/ENavigatorReturn.h"
#include "engine/CNavigatorBase.h"

#include "engine/CNavigatorAStar.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/value_equals.h"
#include "stlport/fable_algorithm.h"

void CNavigatorAStar::CalculateNavigableWidthOfLine(const CNavWayPoint& start, const CNavWayPoint& end,
    float& best_dist_left, float& best_dist_right, bool accept_blockage)
{
    static bool output_world = false;
    if (output_world)
        NavigationManager.OutputWorld(start.Position, start.NavLayer);
    float radius = PInterface->PeekNavigatorRadius(false);
    C2DVector vector = end.Position - start.Position;
    vector.Normalise();
    C2DVector start_pos = start.Position - vector * radius;
    C2DVector end_pos = end.Position + (vector * radius) * PInterface->GetForwardNavigationWidthExtension();
    typedef std::multimap<float, const CANavQuadTreeNode*> OpenList;
    OpenList open_list;
    std::vector<C2DVector> closed_list;
    CNavBlockedQuadTreeNode blocked_node(0, 0);
    const CANavQuadTreeNode* start_node = NavigationManager.GetNodeAt(start_pos, start.NavLayer);
    const CANavQuadTreeNode* end_node = NavigationManager.GetNodeAt(end_pos, end.NavLayer);
    if (!start_node || !end_node || !start_node->IsNavigable() || !end_node->IsNavigable()) {
        best_dist_left = 0.0f;
        best_dist_right = 0.0f;
        return;
    }
    C2DLineF line(start_pos, end_pos);
    float x, y;
    bool on_left;
    float dist = line.GetDist(start_node->GetAreaCovering(), &x, &y, &on_left);
    open_list.insert(std::pair<float, const CANavQuadTreeNode*>(dist, start_node));
    best_dist_left = SteeringAgent->GetMaxDist();
    best_dist_right = SteeringAgent->GetMaxDist();
    float min_width = SteeringAgent->GetRadius(false) * 1.1f;
    while (open_list.size()) {
        OpenList::iterator first_element = open_list.begin();
        const CANavQuadTreeNode* nearest_node = first_element->second;
        dist = first_element->first;
        if (dist > best_dist_left && dist > best_dist_right) {
            if (!accept_blockage) {
                if (best_dist_left < min_width) best_dist_left = min_width;
                if (best_dist_right < min_width) best_dist_right = min_width;
            }
            return;
        }
        closed_list.push_back(nearest_node->GetPosition());
        open_list.erase(open_list.begin());
        const CANavQuadTreeNode* current_neighbour = 0;
        C2DVector first_neighbour;
        bool first_time = true;
        while ((current_neighbour = NavigationManager.GetNextNeighbour(*nearest_node, current_neighbour, first_neighbour, 0)) != 0) {
            if (first_time) {
                first_time = false;
                first_neighbour = current_neighbour->GetPosition();
            }
            if (!(current_neighbour->IsNavigable() || current_neighbour->IsSwitchable())) {
                const CNavBlockedQuadTreeNode* blocked_neighbour = GFDebugPDynamicCast(current_neighbour, (const CNavBlockedQuadTreeNode*)0);
                blocked_node = *blocked_neighbour;
                current_neighbour = &blocked_node;
            }
            if (std::find(closed_list.begin(), closed_list.end(), current_neighbour->GetPosition()) == closed_list.end() &&
                std::find_if(open_list.begin(), open_list.end(), value_equals<float, const CANavQuadTreeNode*>(current_neighbour)) == open_list.end()) {
                if (current_neighbour->IsNavigable()) {
                    if (line.IsWithinDist(current_neighbour->GetPosition(),
                        current_neighbour->GetSize() * 0.5f * (best_dist_left > best_dist_right ? best_dist_left : best_dist_right))) {
                        dist = line.GetDist(current_neighbour->GetAreaCovering(), &x, &y, &on_left);
                        if (x == 0.0f && ((on_left && dist < best_dist_left) || (!on_left && dist < best_dist_right))) {
                            open_list.insert(std::pair<float, const CANavQuadTreeNode*>(dist, current_neighbour));
                            continue;
                        }
                    }
                    closed_list.push_back(current_neighbour->GetPosition());
                } else {
                    closed_list.push_back(current_neighbour->GetPosition());
                    if (line.IsWithinDist(current_neighbour->GetPosition(),
                        current_neighbour->GetSize() * 0.5f * (best_dist_left > best_dist_right ? best_dist_left : best_dist_right))) {
                        dist = line.GetDist(current_neighbour->GetAreaCovering(), &x, &y, &on_left);
                        if (x == 0.0f) {
                            if (on_left) {
                                if (dist < best_dist_left) best_dist_left = dist;
                            } else if (dist < best_dist_right) {
                                best_dist_right = dist;
                            }
                        }
                    }
                }
            }
        }
    }
    if (!accept_blockage) {
        if (best_dist_left < min_width) best_dist_left = min_width;
        if (best_dist_right < min_width) best_dist_right = min_width;
    }
}