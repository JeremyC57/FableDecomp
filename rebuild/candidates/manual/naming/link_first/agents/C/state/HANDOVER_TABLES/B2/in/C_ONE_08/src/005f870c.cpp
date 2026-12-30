// std::__copy_backward_ptrs over std::pair<long, EHeroAbility> -- hands the range to the counted loop
// Leaf: ??$__copy_backward_ptrs@PAU?$pair@JW4EHeroAbility@@@std@@PAU12@@std@@YIPAU?$pair@JW4EHeroAbility@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F870C, oracle length 21 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// are passed to the __fastcall helper @ 0x005F7E23 together with a 1-byte empty tag
// temporary that VC homes in the high byte of the (dead) second argument's slot; the helper's
// result rides through eax. The manifest label (`_Copy_impl<CArray<...>>`) is propagated.
// One of 46 bodies of this shape.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#include "rebuild_abi.h"
#include "engine/EHeroAbility.h"
#include "stlport/fable_containers.h"
typedef std::pair<long, EHeroAbility> TElem;
template TElem* FABLE_FASTCALL std::__copy_backward_ptrs(TElem*, TElem*, TElem*, const std::__false_type&);
