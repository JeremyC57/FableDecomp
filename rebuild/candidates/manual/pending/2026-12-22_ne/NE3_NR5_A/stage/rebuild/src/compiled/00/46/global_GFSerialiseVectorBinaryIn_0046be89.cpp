// GFSerialiseVectorBinaryIn<CReverbEnvironmentEntry>(CMemoryDataInputStream& stream, vector<CReverbEnvironmentEntry>& vec) -- read the element count, resize the vector, then read every entry through its traits
// Leaf: ??$GFSerialiseVectorBinaryIn@VCReverbEnvironmentEntry@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046BE89. 147 bytes, `ret` (__fastcall)
// Identity: Ego_r.pdb / FableWin.pdb name this instance; the load arm of CPersistContext::TransferVector<CReverbEnvironmentEntry> 0x0046BE1F.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, vector<CReverbEnvironmentEntry>::resize 0x0046BF72 (one argument, out of line),
//   CPersistTraits<CReverbEnvironmentEntry>::TransferBinaryIn 0x0046BF1C.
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

template void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream&,std::vector<CReverbEnvironmentEntry>&);
