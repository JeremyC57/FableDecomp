// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
// CNavigatorManager::OutputWorld(const C2DVector& pos, unsigned char nav_layer) -- dump the navigation world reachable from the node under a position to nav.data (the FablePathVisualiser file, else nav.data in the working folder): a "0.0, 0.0, 0.0, 0.0" header, then for each node its covering square's four corners and a type (4 switchable, 0 / 2 / 3 by preferability cost, 1 blocked, 5 a blocked edge cell); a flood fill over GetNextNeighbour with an open stack, a visited-position list and copies of the shared blocked node, which are deleted at the end
// Leaf: ?OutputWorld@CNavigatorManager@@QAEXABVC2DVector@@E@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A15890, 1973 bytes, thiscall `ret 8`, 8-aligned ebp frame (/O2).
// Identity: Ego_r.pdb / FableWin.pdb ?OutputWorld@CNavigatorManager@@QAEXABVC2DVector@@E@Z (FableWin 0x031C7810; lib_navigator_manager.cpp).
//   The catalog label InitializeNavigationData is wrong.
// Statements, block scopes and local names (start_node, file, open_list, closed_list, blocked_list, box, blocked_neighbour, blocked_node,
//   nearest_node, first_neighbour, null_node, first_time, current_neighbour) from FableWin.pdb (module lib_navigator_manager.obj) and
//   FableWin 0x031C7810..0x031C86E0: IsNavigable / GetPosition accessors, GFDebugPDynamicCast before each copy, switch on the cost.
// The same-source callee GetNextNeighbour 0x00A15140 (landed row) has its body ahead of this function, as in retail (the in-TU copy is
//   byte-identical to retail 0x00A15140, 731 bytes): VC7.1 then knows it keeps no &first_neighbour, so first_neighbour's two loads come
//   before its stores at 0x00A15B88 (declaration only: the X store is scheduled between them, DIFFER(1973v1973)). The STLport __find /
//   __find_if bodies are visible for the same reason (FIND_NOINLINE_BODY, FIND_IF_RANDOM_ACCESS_BODY): every empty tag is homed on
//   first_time (frame 0x8C; bare declarations give 0x94).
// Debt (R3, EXTRA_RULES 2026-11-27 step 3): the in-file GetNextNeighbour body is a strong second definition of the landed row
//   0x00A15140 (LNK2005 once object mode links both). The declaration-only spelling changes the leaf (above), and the landed
//   0x00A15140 row models its classes locally, so it cannot yet own an Option S unit with this row: booked as debt (coordinator, 2026-12-08).
// Inferred: the empty-bodied `if (cost != 0x40)` in the first node's default case: FableWin 0x031C7ABC..0x031C7CA6 reports an
//   unexpected cost there through a debug-only error message (DoErrorMessage, GFIntToCharString); retail keeps only the test's
//   virtual call (0x00A159D4 `call [eax+20h]`, result unused). Without it the second call is missing; the in-loop switch has no such test.
// Callees: CNavigatorManager::GetNodeAt 0x00A14F70 / GetNextNeighbour 0x00A15140, CANavQuadTreeNode::GetAreaCovering 0x00A763B0
//   (out of line here), slots 8 GetPreferabilityCost (+0x20) / 9 IsSwitchable (+0x24), CNavBlockedQuadTreeNode copy ctor 0x00A76900,
//   operator new 0x00BFEA1A, free 0x00BFEA14, fopen 0x00BFEDFA, fprintf 0x00BFEDF4, fclose 0x00BFEA20, vector push_back 0x00A17400
//   (const CANavQuadTreeNode*) / 0x00A17440 (CNavBlockedQuadTreeNode*), _M_insert_overflow 0x00A17190 / 0x00A17270 / 0x004416E0
//   (C2DVector), std::__find<C2DVector*> 0x00A169B0, std::__find_if<..., IsSameNavQuadTreeNode> 0x00A16550.
// Data: "wt" 0x0129CB3C, the FablePathVisualiser path 0x0129CAD8, "nav.data" 0x0129CACC, the header 0x0129CAB8, the node format
//   0x0129CA94.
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

class IsSameNavQuadTreeNode { public:
    const CANavQuadTreeNode* Node;
    IsSameNavQuadTreeNode(const CANavQuadTreeNode* node) : Node(node) { }
    bool operator()(const CANavQuadTreeNode* node) const { return *Node == *node; }
};

// The same-source callee 0x00A15140 (landed row; real body, compiled ahead of this function as in retail).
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