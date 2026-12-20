// CCountedPointer<COldFileFormatMapHeader8>::DeleteData(void* data) -- the count block's per-type deleter: deletes the trivially destructible record
// Leaf: ?DeleteData@?$CCountedPointer@VCOldFileFormatMapHeader8@@@@SIXPAX@Z
// Inline-budget: #pragma optimize("s",on) -- kept from HEAD (alignment debt, R1c cannot prove 1->16): the 8 bytes are the same either way; retail places this home 16-aligned with int3 padding.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0050CEB0, oracle length 8 bytes, static __fastcall (pointer in ecx).
// Retail bytes:  push ecx ; call operator delete 0x00BFE9BC ; pop ecx ; ret
// Name (LF4 link-first, 2026-12-19): FableWin.pdb 0x01CC60E0 (one PDB set) ?DeleteData@?$CCountedPointer@VCOldFileFormatMapHeader8@@@@SIXPAX@Z;
//   the count blocks built for this T store 0x0050CEB0 under it (link probe wrong binding: they bound the pick-any copies in 0x0051B940 and 0x0051C2F0).
//   Was a free operator-delete thunk stand-in.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h DeleteData (the in-class `delete static_cast<T*>(data)` body, as
//   the landed copy rows emit it), pick-any like every other instance of the template; the copies in 0x0051B940 and 0x0051C2F0 are comdat_cmp IDENTICAL.
//   T has no shared header (no record layout recovered); a trivially destructible empty class is enough, as the body only frees the block.
#include "engine/CCountedPointer.h"
class COldFileFormatMapHeader8 { };
#pragma optimize("s",on)
template void CCountedPointer<COldFileFormatMapHeader8>::DeleteData(void* data);
