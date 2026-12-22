// Leaf: ?reserve@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXI@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_PAIR_ULONG_CANIMATIONENTRY_SIZE_BODY
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"

template void std::vector<std::pair<unsigned long, CAnimationEntry> >::reserve(unsigned int);
