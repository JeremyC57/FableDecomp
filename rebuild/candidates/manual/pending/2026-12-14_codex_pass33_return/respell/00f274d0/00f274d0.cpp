// Leaf: ??$TransferVectorOfSubComponents@VCHeroSoulsCreatureDef@@@CPersistContext@@QAEXPBDAAV?$vector@VCHeroSoulsCreatureDef@@V?$allocator@VCHeroSoulsCreatureDef@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
// The Creatures field in CHeroSoulsWaveDef is a vector of 52-byte CHeroSoulsCreatureDef objects.
// Its named transfer is the two-argument CPersistContext member template.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS_NAMED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroSoulsCreatureDef.h"
#include "engine/CPersistContext.h"

template void CPersistContext::TransferVectorOfSubComponents<CHeroSoulsCreatureDef>(
    const char*, std::vector<CHeroSoulsCreatureDef>&);
