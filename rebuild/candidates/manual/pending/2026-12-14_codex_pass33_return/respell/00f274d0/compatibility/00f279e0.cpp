// Leaf: ??$uninitialized_fill_n@PAVCHeroSoulsCreatureDef@@IV1@@std@@YIPAVCHeroSoulsCreatureDef@@PAV1@IABV1@@Z
// Flags: /Gr
// The Hero Souls fill-insert calls this STLport instantiation at 00F27926. Its copy constructor is 00F27060.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CHeroSoulsCreatureDef.h"
#include "stlport/fable_containers.h"
namespace std {
template CHeroSoulsCreatureDef* uninitialized_fill_n(CHeroSoulsCreatureDef*, unsigned int, const CHeroSoulsCreatureDef&);
}
