// 006e4950 std::vector<CAnimInit>::_M_allocate_and_copy
// Flags: default
// Leaf: ??$_M_allocate_and_copy@PBVCAnimInit@@@?$vector@VCAnimInit@@V?$allocator@VCAnimInit@@@std@@@std@@IAEPAVCAnimInit@@IPBV2@0@Z
// Inline-budget: retail expands both eleven-word range copies in the growth function.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_CTCTALK_ANIM_RESERVE_CONST_PASS31
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMINIT_STRAFE_CALLED_PASS24
#include "engine/CAnimInit.h"
#include "stlport/fable_containers.h"

template CAnimInit* std::vector<CAnimInit>::_M_allocate_and_copy<const CAnimInit*>(size_type,const CAnimInit*,const CAnimInit*);
