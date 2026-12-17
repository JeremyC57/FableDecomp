// CPersistTraits<signed char>::TransferBinaryIn(CMemoryDataInputStream& stream, signed char& value) -- binary persist read of a 4-byte value narrowed to signed char
// Leaf: ?TransferBinaryIn@?$CPersistTraits@C@@QAEXAAVCMemoryDataInputStream@@AAC@Z
// Naming (PLAN5 CPersistTraits<> unit): the PDB spelling (Ego_r.pdb / FableWin.pdb): the stream and the value by reference, not const;
//   was ?TransferBinaryIn@?$CPersistTraits@E@@QBEXPAUCMemoryDataInputStreamReader@@PAE@Z (stand-in stream class and pointers; the unsigned char instance, which is 0x00405940).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CBD50, 144 bytes, `__fastcall` (the empty traits object in ecx is never read), `ret 8`.
// Callee: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (the inline CMemoryDataInputStream::Read's slow path).
// Shape: the inline Read of a 4-byte long (range check on position + 4, chunk copy or ReadWithSrcChunkOverflow), the long narrowed on
//   the store; each range-check exit gets its own load / store return tail.
// Home (PLAN5 CPersistTraits<> unit, S2_SUBDEF-4 for header-inline member specializations): retail's member is a header inline
//   (engine/CPersistTraits.h's guarded FABLE_RETAIL_CPERSISTTRAITS_NARROW_BINARYIN, the text CThing::SaveBinary 0x004C84B0 and
//   ConstructFromBinarySave 0x004CA390 call out of line); this row emits the same pick-any COMDAT through an address-taking
//   scaffolding helper (comdat_cmp IDENTICAL to their copies). Was a row-local CMemoryDataInputStreamReader / CPersistTraits model.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_NARROW_BINARYIN
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistTraits.h"

namespace {   // Fidelity: scaffolding, not retail (emits the inline specialization's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef void (CPersistTraits<signed char>::*TransferBinaryInSCharPtr)(CMemoryDataInputStream&, signed char&);
TransferBinaryInSCharPtr AddressOfTransferBinaryInSChar() { return &CPersistTraits<signed char>::TransferBinaryIn; }
}
