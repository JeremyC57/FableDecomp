// CCountedPointer<CNavRegionConnection>::DeleteData(void* data) -- the count block's per-type deleter: deletes the trivially destructible record
// Leaf: ?DeleteData@?$CCountedPointer@VCNavRegionConnection@@@@SIXPAX@Z
// Inline-budget: #pragma optimize("s",on) -- kept from HEAD (alignment debt, R1c cannot prove 1->16): the 8 bytes are the same either way; retail places this home 16-aligned with int3 padding.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A7C0A0, oracle length 8 bytes, static __fastcall (pointer in ecx), 16-aligned (int3 padding).
// Retail bytes:  push ecx ; call operator delete 0x00BFE9BC ; pop ecx ; ret
// Name (LF6 link-first, 2026-12-19): FableWin.pdb 0x032A0C00 (one PDB set) ?DeleteData@?$CCountedPointer@VCNavRegionConnection@@@@SIXPAX@Z;
//   the count blocks built for this T store 0x00A7C0A0 under it (CNavRegion::SetAsConnectedToRegion 0x00A786C0 binds that spelling; link
//   probe wrong binding: it bound its own pick-any copy). Was a free operator-delete thunk stand-in.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h DeleteData (the in-class `delete static_cast<T*>(data)` body), pick-any
//   like every other instance of the template; T from the shared engine/CNavRegionConnection.h (no destructor).
#include "engine/CCountedPointer.h"
#include "engine/CNavRegionConnection.h"
#pragma optimize("s",on)
template void CCountedPointer<CNavRegionConnection>::DeleteData(void* data);
