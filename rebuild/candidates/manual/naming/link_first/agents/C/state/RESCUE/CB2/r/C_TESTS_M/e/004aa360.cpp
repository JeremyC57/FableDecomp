// CPersistTraits<double>::TransferBinaryIn(CMemoryDataInputStream&, double&) -- binary persist read of a 4-byte integer widened to double
// Leaf: ?TransferBinaryIn@?$CPersistTraits@N@@QAEXAAVCMemoryDataInputStream@@AAN@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AA360, 109 bytes. Callee: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0.
// Shape: the empty traits object is `this` (ecx, never read); the stream and the output arrive on the
// stack (`ret 8`). The inlined CMemoryDataInputStream::Read widens `position + 4` to __int64 (the
// zero high dword is materialised in eax) and rejects it outside [0, 0x7FFFFFFF]; with 4 bytes
// left in the current chunk it copies the dword from the chunk pointer (+0xC) into the local
// `value` (homed in the dead stream-argument slot), else it defers to ReadWithSrcChunkOverflow.
// The value read is a 4-byte INTEGER (`fild dword`) stored as a double (`fstp qword`): the double
// traits persist the value as a long. Every exit (range fail, overflow read, fast path) ends in
// `fild value ; fstp [out]`.
// Class (account C, 2026-12-26): on engine/CPersistTraits.h and engine/CMemoryDataInputStream.h, without a local reader; the name of both PDBs, called by CPersistContext::Transfer<double> 0x004AB710.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

template <> void CPersistTraits<double>::TransferBinaryIn(CMemoryDataInputStream& stream, double& value)
{
    unsigned long number;
    stream.Read(&number, sizeof(number));
    value = number;
}
