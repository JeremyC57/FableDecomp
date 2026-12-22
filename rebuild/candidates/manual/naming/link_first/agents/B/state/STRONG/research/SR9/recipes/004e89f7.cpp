// Leaf: ??$GFSerialiseVectorBinaryIn@VCDefIndex@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCDefIndex@@V?$allocator@VCDefIndex@@@std@@@std@@@Z
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_FORCEINLINE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_CPERSISTTRAITS_CDEFINDEX_BINARYIN_SIZE_BODY
#define FABLE_RETAIL_CDEFINDEX_INLINE_DEFAULT_CTOR
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/CDefIndex.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<CDefIndex>(CMemoryDataInputStream& is, std::vector<CDefIndex, std::allocator<CDefIndex> >& vec);
