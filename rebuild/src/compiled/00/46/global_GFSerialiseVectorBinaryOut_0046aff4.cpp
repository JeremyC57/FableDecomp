// GFSerialiseVectorBinaryOut<CAtmosBankEntry>(CDataOutputStream& stream, vector<CAtmosBankEntry>& value) -- write the element count, then every entry through its traits
// Leaf: ??$GFSerialiseVectorBinaryOut@VCAtmosBankEntry@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCAtmosBankEntry@@V?$allocator@VCAtmosBankEntry@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046AFF4. 70 bytes, `ret` (__fastcall)
// Identity: Ego_r.pdb / FableWin.pdb name this instance; the save arm of CPersistContext::TransferVector<CAtmosBankEntry> 0x0046AFC6.
// Callees: CDataOutputStream::WriteSLONG 0x00993EB0, CDataOutputStream::WriteULONG 0x00993EA0.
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
template<> FABLE_FORCEINLINE void CPersistTraits<CAtmosBankEntry>::TransferBinaryOut(CDataOutputStream& stream, const CAtmosBankEntry& value)
{
    stream.WriteULONG(value.ID);
    value.Filename.TransferBinaryOut(stream);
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
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream&,std::vector<CAtmosBankEntry>&);
