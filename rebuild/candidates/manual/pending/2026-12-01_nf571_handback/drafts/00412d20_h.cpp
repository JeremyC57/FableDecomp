// GFSerialiseVectorBinaryIn<ETutorialCategory>(CMemoryDataInputStream&, std::vector<ETutorialCategory>&) -- NF571 probe: CPersistTraits.h shared body
// Leaf: ??$GFSerialiseVectorBinaryIn@W4ETutorialCategory@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@W4ETutorialCategory@@V?$allocator@W4ETutorialCategory@@@std@@@std@@@Z
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistTraits.h"
enum ETutorialCategory { };
template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<ETutorialCategory>(CMemoryDataInputStream& is, std::vector<ETutorialCategory>& vec);
