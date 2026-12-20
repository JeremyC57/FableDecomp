// CCountedPointer<C3DBone2>::DeleteData(void* data) -- the count block's per-type deleter: deletes the trivially destructible bone record
// Leaf: ?DeleteData@?$CCountedPointer@VC3DBone2@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A8CB70, oracle length 8 bytes, static __fastcall (pointer in ecx).
// Retail bytes:  push ecx ; call operator delete 0x00BFE9BC ; pop ecx ; ret
// Name (LF6 link-first, 2026-12-19): FableWin.pdb 0x033698A0 (one PDB set) ?DeleteData@?$CCountedPointer@VC3DBone2@@@@SIXPAX@Z; the count
//   blocks built for this T store 0x00A8CB70 under it (link probe wrong binding: they bound the pick-any copy in C3DMesh2::InitialiseBones
//   0x00A8B990). Was a free FreeSelf member stand-in on an empty class.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h DeleteData (the in-class `delete static_cast<T*>(data)` body), pick-any
//   like every other instance of the template; T from the shared engine/C3DBone2.h (no destructor).
#include "engine/CCountedPointer.h"
#include "engine/C3DBone2.h"
template void CCountedPointer<C3DBone2>::DeleteData(void* data);
