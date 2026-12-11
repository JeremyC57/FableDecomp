#pragma optimize("s",on)
// Leaf: ?DeleteData@?$CCountedPointer@VCOldFileFormatHeightMapCell3@@@@SIXPAX@Z
// CCountedPointer<COldFileFormatHeightMapCell3>::DeleteData(void* data) @ 0x00822DF0 -- the counted pointer's per-type deleter,
// `delete static_cast<T*>(data)` for a T without a destructor: push ecx ; call 0x00BFE9BC (??3@YAXPAX@Z) ; pop ecx ; ret.
// Naming (C32X unit b1, 2026-12-11; was the gap-scan stand-in OperatorDelete_thunk_00822df0, catalog _global::OperatorDelete_thunk_00822df0):
//   FableWin.pdb ?DeleteData@?$CCountedPointer@VCOldFileFormatHeightMapCell3@@@@SIXPAX@Z (donor 0x022478B0; one PDB set), the static __fastcall
//   deleter engine/CCountedPointer.h declares for every CCountedPointer<T>; the Codex pass 32 row 0x00825E00 stores this address as the
//   count block's DeleteFunc of a CCountedPointer<COldFileFormatHeightMapCell3> (its relocation binds this spelling). As the landed DeleteData
//   rows do (0x008364B0), the explicit instantiation emits the COMDAT. COldFileFormatHeightMapCell3 is a plain record (no destructor:
//   retail calls operator delete directly, with no null test).
// Layout: the shared engine/CFileFormatBrush.h record (FABLE_RETAIL_CFILEFORMATBRUSH + FABLE_RETAIL_CFILEFORMAT_HEIGHTMAP_V5, as the sibling 0x00825E00 includes it).
#define FABLE_RETAIL_CFILEFORMATBRUSH
#define FABLE_RETAIL_CFILEFORMAT_HEIGHTMAP_V5
#include "engine/CCountedPointer.h"
#include "engine/CFileFormatBrush.h"

template void FABLE_FASTCALL CCountedPointer<COldFileFormatHeightMapCell3>::DeleteData(void*);
