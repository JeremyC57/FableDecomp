// CPersistTraits<unsigned __int64>::TransferBinaryIn(CMemoryDataInputStream& is, unsigned __int64& val) -- read one 8-byte value
// Leaf: ?TransferBinaryIn@?$CPersistTraits@_K@@QAEXAAVCMemoryDataInputStream@@AA_K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044B890, 121 bytes, thiscall `ret 8` (the traits object in ecx is never read).
// Identity: in the PDB name sets (Ego_r.pdb, Ego_d.pdb), the spelling its landed callers bind (CPersistContext::Transfer<unsigned __int64> 0x0044BB00,
//   CEntityRuntimePersistence::LoadFromGameStateBinary 0x00524EC0 and others).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0.
// Shape: the inline stream Read fills a local, and every exit copies the local to the output.
// Home: retail's member is a header inline (engine/fable_runtime_persistence_binary.h, FABLE_RETAIL_ENTITY_SAVE_BINARY_U64_READER), whose pick-any copy
//   0x00521620, 0x00524290, 0x00524EC0 and 0x0057F9E9 emit; this row emits the same pick-any COMDAT through an address-taking scaffolding helper (as 0x00405940).
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?TransferBinaryIn@?$CPersistTraits@_K@@QBEXPAUCMemoryDataInputStreamReader@@PA_K@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#define FABLE_RETAIL_ENTITY_SAVE_BINARY_U64_READER
#include "engine/fable_runtime_persistence_binary.h"

namespace {   // Fidelity: scaffolding, not retail (emits the inline specialization's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef void (CPersistTraits<unsigned __int64>::*TransferBinaryInU64Ptr)(CMemoryDataInputStream&, unsigned __int64&);
TransferBinaryInU64Ptr AddressOfTransferBinaryInU64() { return &CPersistTraits<unsigned __int64>::TransferBinaryIn; }
}
