// CSmallVector<NAnimationEvents::CEvent, 32>::~CSmallVector() -- release the block with delete[] and clear the pointer and the size
// Leaf: ??1?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066C150, 29 bytes, thiscall; no caller. Callee: operator delete[] 0x00BFEB1C.
// Name: FableWin.pdb has ~CSmallVector and Clear of this vector in tc_sound_player.obj; in Fable.exe two functions with the same 29 bytes stand among the functions of that object:
//   0x0066C000 and 0x0066C150.
//   The bytes are equal, so the choice between the names rests on the order of the functions. In FableWin.exe the destructor calls Clear. With these bodies VC7.1 writes
//   Clear before ~CSmallVector (five forms compiled: explicit instantiation and plain use). With a destructor that has the body itself it writes ~CSmallVector first.
//   The object of 0x0066B370 has them in the same order when it is compiled with that destructor, but its order does not fit Fable.exe everywhere: `size`, `allocate` and
//   `operator[]` of its vectors stand elsewhere.
//   So the second is ~CSmallVector. It was named Clear before, by the order of the debug build, which writes the caller first.
// Option S thin row: VC7.1 writes the function in the object of 0x0066C000, included below; no code of its own.
#include "../src/compiled/00/66/CPackedUIntArray_CPackedUIntArray_0066c000.cpp"
