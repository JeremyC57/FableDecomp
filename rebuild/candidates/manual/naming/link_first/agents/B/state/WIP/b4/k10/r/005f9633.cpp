// std::vector<EHeroAbility >::_M_fill_insert -- STLport 4.6: insert n copies of x at pos
// Leaf: ?_M_fill_insert@?$vector@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAEXPAW4EHeroAbility@@IABW43@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F9633, 225 bytes, `ret 0Ch`; callers: the tail jump of insert(pos, n, x)
//   0x005F9C4A and resize(n, x) 0x005F9DF8 (landed stdvector<EHeroAbility>::resize).
// Callees (STLport `__fastcall` helpers of this /Gr TU): __uninitialized_copy(first, last, result, const __false_type&)
//   0x005F79BD (landed), __copy_backward(first, last, result, const random_access_iterator_tag&, int*) 0x005F7C13 (this
//   chunk), uninitialized_fill_n(first, n, x) 0x005F8220 (landed 3-argument front end), _M_insert_overflow(position, x,
//   const __false_type&, fill_len, atend) 0x005F9495. Both `fill` loops are inlined.
// Label correction: the catalog `std_Vector_InsertSingleRealloc` is behavioural; the body is STLport 4.x
//   `_M_fill_insert` verbatim (the landed 0x00594A73 template): `_Tp __x_copy = __x;` lives in the dead n slot,
//   elems_after in the x slot and old_finish in the position slot; every empty tag in the high byte of the x slot
//   (`lea eax,[ebp+13h]`).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#pragma optimize("s", on)
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
template void std::vector<EHeroAbility >::_M_fill_insert(EHeroAbility*, unsigned int, const EHeroAbility&);
