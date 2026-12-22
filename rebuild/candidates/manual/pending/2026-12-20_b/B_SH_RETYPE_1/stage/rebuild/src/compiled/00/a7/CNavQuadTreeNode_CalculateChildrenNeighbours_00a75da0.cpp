// CNavQuadTreeNode::CalculateChildrenNeighbours() -- every child (+0x10..+0x1c) calculates its own children's neighbours (slot 18), then the four children are linked as neighbours around the node: child 0 side 2 -> child 1, child 1 side 0 -> child 3, child 3 side 3 -> child 2, child 2 side 1 -> child 0 (slot 17 with (side, neighbour))
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A75DA0, length 96 bytes.
// Leaf: ?CalculateChildrenNeighbours@CNavQuadTreeNode@@MAEXXZ
// Shape: `this` in esi, each child and its vtable reloaded per call, `ret`.
// Model: the shared headers; children 0..3 are TLNode, TRNode, BLNode, BRNode; slot 17 is SetUpNeighbours.
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_FRIENDNODE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CNavQuadTreeNode.h"

void CNavQuadTreeNode::CalculateChildrenNeighbours()
{
    TLNode->CalculateChildrenNeighbours();
    TRNode->CalculateChildrenNeighbours();
    BLNode->CalculateChildrenNeighbours();
    BRNode->CalculateChildrenNeighbours();
    TLNode->SetUpNeighbours((ENavQuadTreeNeighbours)2, TRNode);
    TRNode->SetUpNeighbours((ENavQuadTreeNeighbours)0, BRNode);
    BRNode->SetUpNeighbours((ENavQuadTreeNeighbours)3, BLNode);
    BLNode->SetUpNeighbours((ENavQuadTreeNeighbours)1, TLNode);
}
