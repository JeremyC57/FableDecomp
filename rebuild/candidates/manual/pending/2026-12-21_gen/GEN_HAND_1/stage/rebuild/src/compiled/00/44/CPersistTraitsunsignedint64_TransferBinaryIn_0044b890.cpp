// CPersistTraits<unsigned __int64>::TransferBinaryIn(CMemoryDataInputStream& is, unsigned __int64& val) -- read one 8-byte value
// Leaf: ?TransferBinaryIn@?$CPersistTraits@_K@@QAEXAAVCMemoryDataInputStream@@AA_K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044B890, 121 bytes, thiscall `ret 8` (the traits object in ecx is never read).
// Identity: in the PDB name sets (Ego_r.pdb, Ego_d.pdb), the spelling its landed callers bind (CPersistContext::Transfer<unsigned __int64> 0x0044BB00,
//   CEntityRuntimePersistence::LoadFromGameStateBinary 0x00524EC0 and others).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0.
// Shape: the inline stream Read (engine/CMemoryDataInputStream.h) fills a local, and every exit copies the local to the output.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?TransferBinaryIn@?$CPersistTraits@_K@@QBEXPAUCMemoryDataInputStreamReader@@PA_K@Z.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

void CPersistTraits<unsigned __int64>::TransferBinaryIn(CMemoryDataInputStream& is, unsigned __int64& val)
{
    unsigned __int64 tval;
    is.Read(&tval, sizeof(tval));
    val = tval;
}
