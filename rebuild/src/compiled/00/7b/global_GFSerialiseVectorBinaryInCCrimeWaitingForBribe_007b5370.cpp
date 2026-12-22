// GFSerialiseVectorBinaryIn<CCrimeWaitingForBribe>(CMemoryDataInputStream& stream, std::vector<CCrimeWaitingForBribe>& out) -- read the count, resize, then read every 8-byte record in place
// Leaf: ??$GFSerialiseVectorBinaryIn@VCCrimeWaitingForBribe@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B5370, 133 bytes, `__fastcall` (stream in ecx, vector in edx). Name: Ego_r.pdb / FableWin.pdb.
// Callees: ReadWithSrcChunkOverflow 0x00993CA0, vector::resize 0x007B5210, CPersistTraits<CCrimeWaitingForBribe>::TransferBinaryIn 0x007B42D0.
// Unit: this file also defines 0x007B42D0, as it did before (then as a second strong body); 0x007B42D0 is an Option S thin row of it. The loop here needs that body visible: VC7.1 then sees that `this` is never touched and gives the traits object the count's stack slot (frame 8 bytes, 12 with a declaration).
// B_SH_FIND_LONG (2026-12-22): owner of the two-function unit; the row-local stream and vector models are replaced by the shared headers. Bytes unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_CPERSISTTRAITS_CCRIMEWAITINGFORBRIBE_BINARYIN
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistTraits.h"
#pragma auto_inline(off)
void CPersistTraits<CCrimeWaitingForBribe>::TransferBinaryIn(CMemoryDataInputStream& is, CCrimeWaitingForBribe& value)
{
    value.DeedHandle = is.ReadSLONG();
    value.Type = static_cast<EOpinionDeedType>(is.ReadSLONG());
}
#pragma auto_inline(on)
template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<CCrimeWaitingForBribe>(CMemoryDataInputStream& is, std::vector<CCrimeWaitingForBribe, std::allocator<CCrimeWaitingForBribe> >& vec);