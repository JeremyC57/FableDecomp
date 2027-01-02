// CSmallVector<const CANavQuadTreeNode*, 8>::Clear() -- release the block with delete[] and clear the pointer and the size
// Leaf: ?Clear@?$CSmallVector@PBVCANavQuadTreeNode@@$07@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7BF70, 26 bytes, thiscall; no caller. Callee: operator delete[] 0x00BFEB1C.
// Name: FableWin.pdb has ~CSmallVector, clear and Clear of this vector in lib_nav_quad_tree.obj; in Fable.exe three functions with the same 26 bytes stand among the functions of
//   that object: 0x00A7BF70, 0x00A7DAD0 and 0x00A7DAF0.
//   The bytes are equal, so the choice between the names rests on the order of the functions. In FableWin.exe ~CSmallVector and clear both call Clear. With these bodies VC7.1 writes
//   Clear, ~CSmallVector, clear (five forms compiled: explicit instantiation and plain use). With a destructor that has the body itself it writes ~CSmallVector first.
//   So the first is Clear.
// Unit: ~CSmallVector 0x00A7DAD0, clear 0x00A7DAF0 are thin rows of this file.
#define FABLE_RETAIL_CSMALLVECTOR_SCHAR_SIZE
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#define FABLE_RETAIL_CSMALLVECTOR_CLEAR_CALLS
#include "engine/CSmallVector.h"
class CANavQuadTreeNode;
template void CSmallVector<const CANavQuadTreeNode*, 8>::Clear();
template CSmallVector<const CANavQuadTreeNode*, 8>::~CSmallVector();
template void CSmallVector<const CANavQuadTreeNode*, 8>::clear();
