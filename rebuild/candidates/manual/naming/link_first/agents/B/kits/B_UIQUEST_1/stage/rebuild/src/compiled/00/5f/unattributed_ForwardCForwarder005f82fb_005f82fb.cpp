// std::__copy_backward_ptrs<EHeroAbility*, EHeroAbility*>(first, last, result, const __false_type&) -- STLport 4.6: forward to the
// random-access __copy_backward with a distance pointer of 0
// Leaf: ??$__copy_backward_ptrs@PAW4EHeroAbility@@PAW41@@std@@YIPAW4EHeroAbility@@PAW41@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F82FB, 21 bytes, `ret 8`, frame pointer kept: first in ecx and last in edx pass straight
//   through; result and the __false_type tag are on the stack.
// Identity: the one callee is __copy_backward<EHeroAbility*, EHeroAbility*, int> 0x005F7C13, called with (first, last, result, a one-byte tag
//   homed in the dead tag slot, 0): STLport's body verbatim, the shape of the landed 0x0048563D and 0x00476497. No direct caller in the image.
//   The earlier name `CForwarder_005f82fb::Forward` was descriptive.
// Form: the text of the landed 0x0048563D. __copy_backward is only declared: with this function's frame-pointer setting VC7.1 would
//   emit a copy of it that differs from 0x005F7C13.
#pragma optimize("s", on)
#pragma optimize("y", off)              // frame pointer kept in this TU
#include "engine/EHeroAbility.h"

#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30      // __copy_backward_ptrs as the __fastcall COMDAT this row is
#include "stlport/fable_containers.h"

namespace std {
template <> EHeroAbility* FABLE_FASTCALL __copy_backward<EHeroAbility*, EHeroAbility*, int>(EHeroAbility*, EHeroAbility*, EHeroAbility*, const random_access_iterator_tag&, int*);   // 0x005F7C13
template EHeroAbility* FABLE_FASTCALL __copy_backward_ptrs<EHeroAbility*, EHeroAbility*>(EHeroAbility*, EHeroAbility*, EHeroAbility*, const __false_type&);
}
