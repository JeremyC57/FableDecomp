// GFSerialiseVectorBinaryOut<CSoundBankEntry>(CDataOutputStream& stream, vector<CSoundBankEntry>& value) -- write the element count, then every entry through its traits
// Leaf: ??$GFSerialiseVectorBinaryOut@VCSoundBankEntry@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046AA91. 77 bytes, `ret` (__fastcall)
// Identity: Ego_r.pdb / FableWin.pdb name this instance; the save arm of CPersistContext::TransferVector<CSoundBankEntry> 0x0046AA63.
// Callees: CDataOutputStream::WriteSLONG 0x00993EB0, CSoundBankEntry::CSoundBankEntry() 0x0046AADE, CPersistTraits<CSoundBankEntry>::TransferBinaryOut 0x0046AAF0.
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
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

inline CSoundBankEntry::CSoundBankEntry() : ID(0) {}   // 0x0046AADE, called here; the traits constructor's own copy expands it, as its home 0x0046ABC4 does
#pragma inline_depth(1)                         // the traits constructor is expanded here, the entry's constructor inside it is called

template<class T>
void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream& stream,std::vector<T>& value)
{
    CPersistTraits<T> traits;
    long count=value.size();
    stream.WriteSLONG(count);
    for(long i=0;i<count;++i)
        traits.TransferBinaryOut(stream,value.begin()[i]);
}
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream&,std::vector<CSoundBankEntry>&);
