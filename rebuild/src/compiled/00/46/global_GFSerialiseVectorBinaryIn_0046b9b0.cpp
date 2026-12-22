// GFSerialiseVectorBinaryIn<CMusicSetEntry>(CMemoryDataInputStream& stream, vector<CMusicSetEntry>& vec) -- read the element count, resize the vector, then read every entry through its traits
// Leaf: ??$GFSerialiseVectorBinaryIn@VCMusicSetEntry@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCMusicSetEntry@@V?$allocator@VCMusicSetEntry@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046B9B0. 155 bytes, `ret` (__fastcall)
// Identity: Ego_r.pdb / FableWin.pdb name this instance; the load arm of CPersistContext::TransferVector<CMusicSetEntry> 0x0046B92A.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, vector<CMusicSetEntry>::resize 0x0046BB59 (two arguments, out of line),
//   CPersistTraits<CMusicSetEntry>::TransferBinaryIn 0x0046BA4B.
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
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_PALETTE_BUILD_PASS30             // resize(n) expanded here
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CSoundDef.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

template void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream&,std::vector<CMusicSetEntry>&);
