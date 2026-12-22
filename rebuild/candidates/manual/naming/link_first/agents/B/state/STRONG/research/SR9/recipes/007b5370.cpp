// Leaf: ??$GFSerialiseVectorBinaryIn@VCCrimeWaitingForBribe@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@Z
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
