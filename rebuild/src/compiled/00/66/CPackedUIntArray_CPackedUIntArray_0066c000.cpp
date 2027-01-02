// CSmallVector<NAnimationEvents::CEvent, 32>::Clear() -- release the block with delete[] and clear the pointer and the size
// Leaf: ?Clear@?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066C000, 29 bytes, thiscall; no caller. Callee: operator delete[] 0x00BFEB1C.
// Name: FableWin.pdb has ~CSmallVector and Clear of this vector in tc_sound_player.obj; in Fable.exe two functions with the same 29 bytes stand among the functions of that object:
//   0x0066C000 and 0x0066C150.
//   The bytes are equal, so the choice between the names rests on the order of the functions. In FableWin.exe the destructor calls Clear. With these bodies VC7.1 writes
//   Clear before ~CSmallVector (five forms compiled: explicit instantiation and plain use). With a destructor that has the body itself it writes ~CSmallVector first.
//   The object of 0x0066B370 has them in the same order when it is compiled with that destructor, but its order does not fit Fable.exe everywhere: `size`, `allocate` and
//   `operator[]` of its vectors stand elsewhere.
//   So the first is Clear. It was named ~CSmallVector before, by the order of the debug build, which writes the caller first.
// Unit: ~CSmallVector 0x0066C150 is a thin row of this file.
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#define FABLE_RETAIL_CSMALLVECTOR_CLEAR_CALLS
#include "engine/CSmallVector.h"
#include "engine/NAnimationEvents_CEvent.h"
template void CSmallVector<NAnimationEvents::CEvent, 32>::Clear();
template CSmallVector<NAnimationEvents::CEvent, 32>::~CSmallVector();
