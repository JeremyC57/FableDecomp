// Leaf: ?OutputWorld@CNavigatorManager@@QAEXABVC2DVector@@E@Z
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

class IsSameNavQuadTreeNode { public:
    const CANavQuadTreeNode* Node;
    IsSameNavQuadTreeNode(const CANavQuadTreeNode* node) : Node(node) { }
    bool operator()(const CANavQuadTreeNode* node) const { return *Node == *node; }
};

void CNavigatorManager::OutputWorld(const C2DVector& pos, unsigned char nav_layer)
{
    std::vector<const CANavQuadTreeNode*> open_list;
    std::vector<C2DVector> closed_list;
    std::vector<CNavBlockedQuadTreeNode*> blocked_list;
    const CANavQuadTreeNode* start_node = GetNodeAt(pos, nav_layer);
    if (start_node == NULL)
        return;
    FILE* file = fopen("C:\\Documents and Settings\\mducker\\My Documents\\Visual Studio Projects\\FablePathVisualiser\\nav.data", "wt");
    if (file == NULL)
        file = fopen("nav.data", "wt");
    if (file == NULL)
        return;
    fprintf(file, "0.0, 0.0, 0.0, 0.0\n");
    if (start_node->IsSwitchable()) {
        C2DBoxF box = start_node->GetAreaCovering();
        fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 4);
        open_list.push_back(start_node);
    } else if (start_node->IsNavigable()) {
        C2DBoxF box = start_node->GetAreaCovering();
        switch (start_node->GetPreferabilityCost()) {
        case 0:
            fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 0);
            break;
        case 0x80:
            fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 2);
            break;
        default:
            if (start_node->GetPreferabilityCost() != 0x40) {
                // Inferred (see the header): FableWin reports the unexpected cost here in the debug build only.
            }
            fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 3);
            break;
        }
        open_list.push_back(start_node);
    } else {
        C2DBoxF box = start_node->GetAreaCovering();
        fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 1);
        const CNavBlockedQuadTreeNode* blocked_neighbour = GFDebugPDynamicCast(start_node, (const CNavBlockedQuadTreeNode*)0);
        CNavBlockedQuadTreeNode* blocked_node = new CNavBlockedQuadTreeNode(*blocked_neighbour);
        blocked_list.push_back(blocked_node);
        open_list.push_back(blocked_node);
    }
    while (open_list.size()) {
        const CANavQuadTreeNode* nearest_node = open_list.back();
        closed_list.push_back(nearest_node->GetPosition());
        open_list.pop_back();
        const CANavQuadTreeNode* current_neighbour = NULL;
        C2DVector first_neighbour;
        bool first_time = true;
        bool null_node = false;
        while ((current_neighbour = GetNextNeighbour(*nearest_node, current_neighbour, first_neighbour, &null_node)) != NULL) {
            if (first_time) {
                first_time = false;
                first_neighbour = current_neighbour->GetPosition();
            }
            if (!(current_neighbour->IsNavigable() || current_neighbour->IsSwitchable())) {
                const CNavBlockedQuadTreeNode* blocked_neighbour = GFDebugPDynamicCast(current_neighbour, (const CNavBlockedQuadTreeNode*)0);
                CNavBlockedQuadTreeNode* blocked_node = new CNavBlockedQuadTreeNode(*blocked_neighbour);
                current_neighbour = blocked_node;
                blocked_list.push_back(blocked_node);
            }
            if (std::find(closed_list.begin(), closed_list.end(), current_neighbour->GetPosition()) == closed_list.end()
                && std::find_if(open_list.begin(), open_list.end(), IsSameNavQuadTreeNode(current_neighbour)) == open_list.end()) {
                if (current_neighbour->IsSwitchable()) {
                    C2DBoxF box = current_neighbour->GetAreaCovering();
                    fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 4);
                    open_list.push_back(current_neighbour);
                } else if (current_neighbour->IsNavigable()) {
                    C2DBoxF box = current_neighbour->GetAreaCovering();
                    switch (current_neighbour->GetPreferabilityCost()) {
                    case 0:
                        fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 0);
                        break;
                    case 0x80:
                        fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 2);
                        break;
                    default:
                        fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 3);
                        break;
                    }
                    open_list.push_back(current_neighbour);
                } else if (null_node) {
                    C2DBoxF box = current_neighbour->GetAreaCovering();
                    fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 5);
                    closed_list.push_back(current_neighbour->GetPosition());
                } else {
                    C2DBoxF box = current_neighbour->GetAreaCovering();
                    fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 1);
                    open_list.push_back(current_neighbour);
                }
            }
        }
    }
    if (file)
        fclose(file);
    while (blocked_list.size()) {
        CNavBlockedQuadTreeNode* blocked_node = blocked_list.back();
        blocked_list.pop_back();
        delete blocked_node;
    }
}