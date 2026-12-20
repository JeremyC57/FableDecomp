// CCountedPointer<C3DAnimationSequence>::DeleteData(void* data) -- the count block's per-type deleter: deletes the object (no destructor runs: retail calls operator delete only)
// Leaf: ?DeleteData@?$CCountedPointer@VC3DAnimationSequence@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A51190, oracle length 8 bytes, static __fastcall (pointer in ecx).
// Retail bytes:  push ecx ; call operator delete 0x00BFE9BC ; pop ecx ; ret
// Name (LF6 link-first, 2026-12-19): FableWin.pdb 0x032302B0 (one PDB set) ?DeleteData@?$CCountedPointer@VC3DAnimationSequence@@@@SIXPAX@Z; the
//   CCountedPointer<C3DAnimationSequence>::Reset 0x00A52CE0 stores 0x00A51190 as the count block's delete function. Was a free FreeSelf member stand-in on an empty class.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h DeleteData (the in-class `delete static_cast<T*>(data)` body), pick-any
//   like every other instance of the template; T from the shared engine/C3DAnimationSequence.h (no destructor declared).
#include "engine/CCountedPointer.h"
#include "engine/C3DAnimationSequence.h"
template void CCountedPointer<C3DAnimationSequence>::DeleteData(void* data);
