// std::__copy_backward for EHeroAbility -- STLport 4.6: copy [first, last) so that it ends at result
// Leaf: ??$__copy_backward@PAW4EHeroAbility@@PAW41@H@std@@YIPAW4EHeroAbility@@PAW41@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F7C13, 39 bytes, `ret 0Ch` (/Gr TU: first in ecx, last in edx; result,
//   the const-ref iterator tag and the null Distance* on the stack).
// Callers: the `__copy_backward_ptrs(first, last, result, __false_type)` forwarder 0x005F82FB and the 4-byte
//   vector `_M_fill_insert` 0x005F9633 (both in the CTCInventoryAbilities TU).
// Label correction: the catalog `_Copy_backward<CDefIndex*,CDefIndex*>` is propagated; the body is STLport
//   `__copy_backward(first, last, result, random_access_iterator_tag, _Distance*)` (`*--result = *--last` per element).
//   The element is a 4-byte non-POD-for-traits word (an enum such as EHeroAbility, which STLport does not treat as
//   trivially assignable).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
template EHeroAbility* __fastcall std::__copy_backward(EHeroAbility*, EHeroAbility*, EHeroAbility*, const std::random_access_iterator_tag&, int*);
