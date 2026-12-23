// std::vector<EHeroAbility >::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@IAEXPAW4EHeroAbility@@ABW43@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F9495, 180 bytes, `ret 14h`; callers: _M_fill_insert 0x005F9633 (this
//   chunk) and push_back 0x005F9BCD (landed callers declare it as vector<EHeroAbility>::push_back).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the inline allocate / deallocate), __uninitialized_copy(first, last,
//   result, const __false_type&) 0x005F79BD (landed, `/Gr` `__fastcall`).
// Label correction: the catalog `Vector_CopyAndReallocate_UnsignedInt` is behavioural; the body is STLport 4.x
//   `_M_insert_overflow` (the landed 0x005B3275 template) for an element STLport does not treat as POD (an enum: the
//   placement null tests and the __false_type helper), with `__uninitialized_fill_n` and `_M_clear` inlined (the element's
//   destructor is trivial, so `_M_clear` is only the deallocate's `if (p) free(p)`).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#pragma optimize("s", on)
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
template void std::vector<EHeroAbility >::_M_insert_overflow(EHeroAbility*, const EHeroAbility&, const std::__false_type&, unsigned int, bool);
