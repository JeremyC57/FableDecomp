// CPersistTraits<CReverbEnvironmentEntry>::TransferBinaryIn(CMemoryDataInputStream& stream, CReverbEnvironmentEntry& value) -- binary read of one entry
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCReverbEnvironmentEntry@@@@QAEXAAVCMemoryDataInputStream@@AAVCReverbEnvironmentEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046BF1C. 86 bytes, `ret 8`
// Identity: Ego_r.pdb + FableWin.pdb; only caller GFSerialiseVectorBinaryIn<CReverbEnvironmentEntry> 0x0046BE89.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_CTORS            // default constructors of the entry classes
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CSoundDef.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)                        // after the includes (GOTCHAS F519-3)

template<> void CPersistTraits<CReverbEnvironmentEntry>::TransferBinaryIn(CMemoryDataInputStream& stream, CReverbEnvironmentEntry& value)
{
    stream.Read(&value, sizeof(CReverbEnvironmentEntry));
}
