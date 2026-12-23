// Leaf: ?resize@?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEXIABVC2DVector@@@Z
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::vector<C2DVector>::resize(unsigned int, const C2DVector&);
