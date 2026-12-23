// CSmallVector<const CANavQuadTreeNode*, 8>::~CSmallVector() -- frees the elements and sets the vector to empty
// Leaf: ??1?$CSmallVector@PBVCANavQuadTreeNode@@$07@@QAE@XZ
// Name: FableWin.pdb lib_nav_quad_tree.obj no. 267, 0x03295D90 (one PDB). The class: Ego_r.pdb, 8 bytes, Start +0, Size +4 (signed char); it is
//   CNavNavigableLeafNode::Neighbours (+0x14).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7BF70, 26 bytes; no caller is left (the leaf node's functions expand it). It stands in the quad tree unit, before
//   CCountedPointer<CNavRegionConnection>::DeleteData 0x00A7C0A0 (no. 368 and its group), as in the PDB; the protected Clear (no. 511) comes after 0x00A7CB90 there.
// Body: engine/CSmallVector.h.
#define FABLE_RETAIL_CSMALLVECTOR_SCHAR_SIZE
#include "engine/CSmallVector.h"
class CANavQuadTreeNode;
template CSmallVector<const CANavQuadTreeNode*, 8>::~CSmallVector();
