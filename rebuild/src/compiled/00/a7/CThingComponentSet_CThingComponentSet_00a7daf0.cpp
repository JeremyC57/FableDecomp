// CSmallVector<const CANavQuadTreeNode*, 8>::Clear() -- release the block with delete[] and clear the pointer and the size
// Leaf: ?Clear@?$CSmallVector@PBVCANavQuadTreeNode@@$07@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7DAF0, 28 bytes, thiscall. Callee: operator delete[] 0x00BFEB1C.
// Name: descriptive (no PDB name set lists this instance of the class): it stands before resize of the same class (0x00A7DB10);
//   two equal bodies, Clear stands behind the destructor, as at 0x0066C000 and 0x0066C150.
#define FABLE_RETAIL_CSMALLVECTOR_SCHAR_SIZE
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#include "engine/CSmallVector.h"
class CANavQuadTreeNode;
template void CSmallVector<const CANavQuadTreeNode*, 8>::Clear();
