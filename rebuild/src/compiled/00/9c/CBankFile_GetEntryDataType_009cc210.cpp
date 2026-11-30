// CBankFile::GetEntryDataType(unsigned long index) const -- the entry's data type from the packed array or the 1-based runtime record
// Leaf: ?GetEntryDataType@CBankFile@@QBEKK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CC210 (38 bytes, `ret 4` / tail jump).
// Callees: CPackedUIntArray::operator[] @ 0x00A629F0 (tail jump, the argument slot rewritten to index-1).
// Shape: packed banks forward to PackedDataType[index-1] as a sibling call (the one-argument thiscall shape lets VC7.1 rewrite the
//   argument slot and jump); unpacked banks widen the runtime record's DataType byte (movzx).
// Header port (NF554, 2026-11-30; NF524 port_onto_header / R522-7, as NF550's 0x009CC3B0): the CBankFile_Retail stand-in view replaced
//   by the shared engine/CBankFile.h (retail layout, sizeof 0x110 asserted; PackedDataType +0x58, RuntimeData +0x20) with the switches of
//   the landed 0x009CC3B0. Ego_r.pdb / FableWin.pdb ?GetEntryDataType@CBankFile@@QBEKK@Z, which the table already binds to this address
//   (witness 0x009C9070). Was ?GetEntryDataType@CBankFile_Retail@@QBEKK@Z.
// Row-carried pick-any form (NF535-1 / NF543-3, accepted as NF550-1): engine/CBankFile.h (FABLE_RETAIL_CBANKFILE_FILENAMEINDICES) defines
//   the body inline in the class, and the landed census objects 0x009CC8B0 / 0x009CCEF0 / 0x009CDA70 / 0x009CEC60 / 0x009CF3A0 already
//   emit it pick-any; a strong out-of-line definition (the PASS31 owner switch) adds a duplicate with 0x009CC8B0 (evidence/v1_strong).
//   A TU-local user compiled with inline_depth(0) emits the header's body as this row's COMDAT copy.
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CBankFile.h"

namespace {
#pragma inline_depth(0)
unsigned long UseGetEntryDataType(const CBankFile& bank, unsigned long index)
{
    return bank.GetEntryDataType(index);
}
#pragma inline_depth()
}
