// CSmallVector<const CANavQuadTreeNode*, 8>::clear() -- release the block with delete[] and clear the pointer and the size
// Leaf: ?clear@?$CSmallVector@PBVCANavQuadTreeNode@@$07@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7DAF0, 26 bytes, thiscall; no caller. Callee: operator delete[] 0x00BFEB1C.
// Name: FableWin.pdb has ~CSmallVector, clear and Clear of this vector in lib_nav_quad_tree.obj; in Fable.exe three functions with the same 26 bytes stand among the functions of
//   that object: 0x00A7BF70, 0x00A7DAD0 and 0x00A7DAF0.
//   The bytes are equal, so the choice between the names rests on the order of the functions. In FableWin.exe ~CSmallVector and clear both call Clear. With these bodies VC7.1 writes
//   Clear, ~CSmallVector, clear (five forms compiled: explicit instantiation and plain use). With a destructor that has the body itself it writes ~CSmallVector first.
//   So the third is clear. It stands between ~CSmallVector 0x00A7DAD0 and resize 0x00A7DB10, as in FableWin.pdb. It was named Clear before.
// Option S thin row: VC7.1 writes the function in the object of 0x00A7BF70, included below; no code of its own.
#include "../src/compiled/00/a7/CThingComponentSet_CThingComponentSet_00a7bf70.cpp"
