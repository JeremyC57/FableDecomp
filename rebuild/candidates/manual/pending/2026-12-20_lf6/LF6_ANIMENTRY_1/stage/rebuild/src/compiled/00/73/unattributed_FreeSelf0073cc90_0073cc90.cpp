// CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::DeleteData(void* data) -- the count block's per-type deleter: deletes the trivially destructible animation entry
// Leaf: ?DeleteData@?$CCountedPointer@VCAnimEntryLite@NAnimationEntryBodge@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073CC90, oracle length 8 bytes, static __fastcall (pointer in ecx).
// Retail bytes:  push ecx ; call operator delete 0x00BFE9BC ; pop ecx ; ret
// Name (LF6 link-first, 2026-12-19): FableWin.pdb 0x024C52F0 (one PDB set) ?DeleteData@?$CCountedPointer@VCAnimEntryLite@NAnimationEntryBodge@@@@SIXPAX@Z; the
//   CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> constructor 0x0073D180 and Reset 0x00863090 store 0x0073CC90 as the count block's delete function.
//   Was a free FreeSelf member stand-in on an empty class.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h DeleteData (the in-class `delete static_cast<T*>(data)` body), pick-any
//   like every other instance of the template; T from the shared engine/NAnimationEntryBodge_CAnimEntryLite.h (no destructor).
#include "engine/CCountedPointer.h"
#include "engine/NAnimationEntryBodge_CAnimEntryLite.h"
template void CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::DeleteData(void* data);
