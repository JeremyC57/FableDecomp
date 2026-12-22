// CPersistTraits<CMusicEntry>::TransferBinaryIn(CMemoryDataInputStream& stream, CMusicEntry& value) -- binary read of one music entry: ID, Filename through its own reader, Gain, CacheToHD
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCMusicEntry@@@@QAEXAAVCMemoryDataInputStream@@AAVCMusicEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046B545. 277 bytes, `ret 8`
// Identity: Ego_r.pdb + FableWin.pdb; only caller GFSerialiseVectorBinaryIn<CMusicEntry> 0x0046B4AB. The earlier text took both arguments as pointers.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, CDefString::TransferBinaryIn 0x0044FC00. Form of the landed twin 0x004E9E0B.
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
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

template<> void CPersistTraits<CMusicEntry>::TransferBinaryIn(CMemoryDataInputStream& stream, CMusicEntry& value)
{
    value.ID = stream.ReadULONG();
    value.Filename.TransferBinaryIn(stream);
    value.Gain = stream.ReadFloat();
    value.CacheToHD = stream.ReadEBOOL();
}
