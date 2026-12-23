// std::uninitialized_fill_n for EHeroAbility -- STLport 4.6: fill n raw elements with x and return the end
// Leaf: ??$uninitialized_fill_n@PAW4EHeroAbility@@IW41@@std@@YIPAW4EHeroAbility@@PAW41@IABW41@@Z
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#pragma optimize("s", on)
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
template EHeroAbility* __fastcall std::uninitialized_fill_n(EHeroAbility*, unsigned int, const EHeroAbility&);
