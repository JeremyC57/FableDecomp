// CPersistTraits<CMusicEntry>::TransferBinaryOut(CDataOutputStream& stream, const CMusicEntry& value) -- write one music entry: ID, Filename index, Gain, CacheToHD
// Leaf: ?TransferBinaryOut@?$CPersistTraits@VCMusicEntry@@@@QAEXAAVCDataOutputStream@@ABVCMusicEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046B46E. 61 bytes, `ret 8`
// Identity: Ego_r.pdb + FableWin.pdb; only caller GFSerialiseVectorBinaryOut<CMusicEntry> 0x0046B422. The earlier text took both arguments as pointers.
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
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER            // CDefString::TransferBinaryOut: WriteSLONG(TablePos)
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CSoundDef.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template<> void CPersistTraits<CMusicEntry>::TransferBinaryOut(CDataOutputStream& stream, const CMusicEntry& value)
{
    stream.WriteULONG(value.ID);
    value.Filename.TransferBinaryOut(stream);
    stream.WriteFloat(value.Gain);
    stream.WriteEBOOL(value.CacheToHD);
}
