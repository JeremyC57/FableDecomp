// GFSerialiseVectorBinaryOut<CReverbEnvironmentEntry>(CDataOutputStream& stream, vector<CReverbEnvironmentEntry>& value) -- write the element count, then every entry through its traits
// Leaf: ??$GFSerialiseVectorBinaryOut@VCReverbEnvironmentEntry@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046BE4D. 60 bytes, `ret` (__fastcall)
// Identity: Ego_r.pdb / FableWin.pdb name this instance; the save arm of CPersistContext::TransferVector<CReverbEnvironmentEntry> 0x0046BE1F.
// Callees: CDataOutputStream::WriteSLONG 0x00993EB0, the virtual CDataOutputStream::Write(const void*, long), slot 4.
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
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CSoundDef.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)                        // after the includes (GOTCHAS F519-3)

// The traits' writer is expanded here (`__forceinline`: this size unit would call a plain inline member).
template<> FABLE_FORCEINLINE void CPersistTraits<CReverbEnvironmentEntry>::TransferBinaryOut(CDataOutputStream& stream, const CReverbEnvironmentEntry& value)
{
    stream.Write(&value, sizeof(CReverbEnvironmentEntry));
}

template<class T>
void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream& stream,std::vector<T>& value)
{
    CPersistTraits<T> traits;
    long count=value.size();
    stream.WriteSLONG(count);
    for(long i=0;i<count;++i)
        traits.TransferBinaryOut(stream,value[i]);
}
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream&,std::vector<CReverbEnvironmentEntry>&);
