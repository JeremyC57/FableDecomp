// std::__copy_backward_aux over std::pair<long, EHeroAbility> -- hands the range to the counted loop
// Leaf: ??$__copy_backward_aux@PAU?$pair@JW4EHeroAbility@@@std@@PAU12@@std@@YIPAU?$pair@JW4EHeroAbility@@@0@PAU10@00ABU__true_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F8DFD, oracle length 21 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// are passed to the __fastcall helper @ 0x005F7E23 together with a 1-byte empty tag
// temporary that VC homes in the high byte of the (dead) second argument's slot; the helper's
// result rides through eax. The manifest label (`_Copy_impl<CArray<...>>`) is propagated.
// One of 46 bodies of this shape.
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_COPY_BACKWARD_FORCEINLINE
#include "rebuild_abi.h"
#include "engine/EHeroAbility.h"
#include "stlport/fable_containers.h"
typedef std::pair<long, EHeroAbility> TElem;

namespace std {
template <class I, class O> O FABLE_FASTCALL __copy_backward_aux(I first, I last, O result, const __true_type&)
{
    return __copy_backward_ptrs(first, last, result, __false_type());
}
}
template TElem* FABLE_FASTCALL std::__copy_backward_aux(TElem*, TElem*, TElem*, const std::__true_type&);
