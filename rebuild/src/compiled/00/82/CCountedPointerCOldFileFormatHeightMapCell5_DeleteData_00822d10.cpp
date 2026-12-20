// CCountedPointer<COldFileFormatHeightMapCell5>::DeleteData(void* data) -- the count block's per-type deleter: deletes the trivially destructible record
// Leaf: ?DeleteData@?$CCountedPointer@VCOldFileFormatHeightMapCell5@@@@SIXPAX@Z
// Inline-budget: #pragma optimize("s",on) -- kept from HEAD (alignment debt, R1c cannot prove 1->16): the 8 bytes are the same either way; retail places this home 16-aligned with int3 padding.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00822D10, oracle length 8 bytes, static __fastcall (pointer in ecx).
// Retail bytes:  push ecx ; call operator delete 0x00BFE9BC ; pop ecx ; ret
// Name (LF4 link-first, 2026-12-19): FableWin.pdb 0x02246D30 (one PDB set) ?DeleteData@?$CCountedPointer@VCOldFileFormatHeightMapCell5@@@@SIXPAX@Z;
//   the count blocks built for this T store 0x00822D10 under it (link probe wrong binding: they bound the pick-any copies in 0x00826C90 and 0x00826F10).
//   Was a free operator-delete thunk stand-in.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h DeleteData (the in-class `delete static_cast<T*>(data)` body, as
//   the landed copy rows emit it), pick-any like every other instance of the template; the copies in 0x00826C90 and 0x00826F10 are comdat_cmp IDENTICAL.
//   T from the shared engine/CFileFormatBrush.h (the packed retail file records).
#define FABLE_RETAIL_CFILEFORMATBRUSH
#define FABLE_RETAIL_CFILEFORMAT_HEIGHTMAP_V5
#define FABLE_RETAIL_CFILEFORMAT_MAPHEADER
#define FABLE_RETAIL_CFILEFORMAT_OLDMAPHEADER12
#include "engine/CCountedPointer.h"
#include "engine/CFileFormatBrush.h"
#pragma optimize("s",on)
template void CCountedPointer<COldFileFormatHeightMapCell5>::DeleteData(void* data);
