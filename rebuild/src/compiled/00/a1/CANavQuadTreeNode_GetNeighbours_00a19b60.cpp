// CANavQuadTreeNode::GetNeighbours() -- the base node has no neighbour list: returns 0
// Leaf: ?GetNeighbours@CANavQuadTreeNode@@UAEPAV?$CSmallVector@PBVCANavQuadTreeNode@@$07@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A19B60, 3 bytes (`xor eax,eax ; ret`).
// Identity: slot 1 of ??_7CANavQuadTreeNode@@6B@ 0x0129CBBC (RTTI .?AVCANavQuadTreeNode@@); FableWin.pdb
//   ?GetNeighbours@CANavQuadTreeNode@@UAEPAV?$CSmallVector@PBVCANavQuadTreeNode@@$07@@XZ (one PDB set; the non-const overload, declared
//   second, takes the earlier slot). wfn3 (2026-12-01): was the free stand-in ?CANavQuadTreeNode_GetNeighbours@@YIHXZ shared with 0x00A19B50.
#define FABLE_RETAIL_CANAVQUADTREENODE
#include "engine/CANavQuadTreeNode.h"

CSmallVector<const CANavQuadTreeNode*, 8>* CANavQuadTreeNode::GetNeighbours()
{
    return 0;
}
