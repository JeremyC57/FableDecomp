// CSmallVector<CThingComponentSet::CEntry, 8>::~CSmallVector() -- release the block with delete[] and clear the pointer and the size
// Leaf: ??1?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044F6A0, 26 bytes, thiscall; no caller. Callee: operator delete[] 0x00BFEB1C.
// Name: FableWin.pdb has Clear, ~CSmallVector and ~CThingComponentSet of this vector in definition_manager.obj; in Fable.exe three functions with the same 26 bytes stand among
//   the functions of that object: 0x0044C160, 0x0044F6A0 and 0x00450BA0.
//   The bytes are equal, so the choice between the names rests on the order of the functions. In FableWin.exe ~CThingComponentSet calls ~CSmallVector, and that calls Clear. With these bodies VC7.1 writes
//   Clear before ~CSmallVector (five forms compiled: explicit instantiation and plain use). With a destructor that has the body itself it writes ~CSmallVector first.
//   The last of the three is ~CThingComponentSet, known from its caller ~CThingBaseDef 0x00454B4C. So the second is ~CSmallVector.
// Option S thin row: VC7.1 writes the function in the object of 0x0044C160, included below; no code of its own.
#include "../src/compiled/00/44/CThingComponentSet_CThingComponentSet_0044c160.cpp"
