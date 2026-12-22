// GFSerialiseVectorBinaryIn<CMusicEntry>(CMemoryDataInputStream& stream, vector<CMusicEntry>& vec) -- read the element count, resize the vector, then read every music entry through its traits
// Leaf: ??$GFSerialiseVectorBinaryIn@VCMusicEntry@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCMusicEntry@@V?$allocator@VCMusicEntry@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046B4AB. 154 bytes, `ret` (__fastcall)
// Identity: Ego_r.pdb / FableWin.pdb name this instance; the load arm of CPersistContext::TransferVector<CMusicEntry> 0x0046B3F4.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, vector<CMusicEntry>::resize(size_type) 0x0046B65A (out of line),
//   CPersistTraits<CMusicEntry>::TransferBinaryIn 0x0046B545. Form of the landed twin 0x004E9D71.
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

template void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream&,std::vector<CMusicEntry>&);
