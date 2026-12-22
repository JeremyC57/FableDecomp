// Leaf: ?_M_insert_overflow@
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#pragma optimize("s", on)
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
template void std::vector<EHeroAbility >::_M_insert_overflow(EHeroAbility*, const EHeroAbility&, const std::__false_type&, unsigned int, bool);
