// GFSerialiseVectorBinaryIn<CSoundBankEntry>(CMemoryDataInputStream& stream, vector<CSoundBankEntry>& vec) -- read the element count, resize the vector, then read every entry through its traits
// Leaf: ??$GFSerialiseVectorBinaryIn@VCSoundBankEntry@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046AB33. 145 bytes, `ret` (__fastcall)
// Identity: Ego_r.pdb / FableWin.pdb name this instance; the load arm of CPersistContext::TransferVector<CSoundBankEntry> 0x0046AA63.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, vector<CSoundBankEntry>::resize 0x0046ACA8 (one argument, out of line),
//   CPersistTraits<CSoundBankEntry>::CPersistTraits() 0x0046ABC4, CPersistTraits<CSoundBankEntry>::TransferBinaryIn 0x0046ABD6.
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
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CSoundDef.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

template <> CPersistTraits<CSoundBankEntry>::CPersistTraits();   // out of line in retail (0x0046ABC4)
template void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream&,std::vector<CSoundBankEntry>&);
