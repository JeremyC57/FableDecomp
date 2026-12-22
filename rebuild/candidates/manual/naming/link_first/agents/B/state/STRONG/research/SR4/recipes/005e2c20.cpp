// Leaf: ??$_M_range_insert@PAU?$pair@KVCAnimationEntry@@@std@@@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXPAU?$pair@KVCAnimationEntry@@@1@00ABUforward_iterator_tag@1@@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#include "rebuild_abi.h"   // at global scope: the DECL opt-in includes it inside namespace std
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"

template void std::vector<std::pair<unsigned long, CAnimationEntry> >::_M_range_insert(std::pair<unsigned long, CAnimationEntry>*,
    std::pair<unsigned long, CAnimationEntry>*, std::pair<unsigned long, CAnimationEntry>*, const std::forward_iterator_tag&);
