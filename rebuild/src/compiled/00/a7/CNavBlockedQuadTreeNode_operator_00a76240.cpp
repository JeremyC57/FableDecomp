// CNavBlockedQuadTreeNode::operator=(const CNavBlockedQuadTreeNode&) -- copy position, level and layer of the node; the vptr, LeafNode and Blocked stay
// Leaf: ??4CNavBlockedQuadTreeNode@@QAEABV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A76240, 37 bytes.
// Retail bytes:  mov eax,ecx ; mov ecx,[esp+4] ; cmp eax,ecx ; je R ; (copy +4,+8 dwords, +0Ch,+0Dh bytes) ; R: ret 4
// Members: of the base CANavQuadTreeNode (Ego_r.pdb).
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#include "engine/CNavBlockedQuadTreeNode.h"

const CNavBlockedQuadTreeNode& CNavBlockedQuadTreeNode::operator=(const CNavBlockedQuadTreeNode& other)
{
    if (this != &other) {
        Position      = other.Position;
        QuadTreeLevel = other.QuadTreeLevel;
        NavLayer      = other.NavLayer;
    }
    return *this;
}
