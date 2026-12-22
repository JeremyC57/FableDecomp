// std::vector<CFadeInFadeOutBase >::_M_fill_insert -- STLport 4.6: insert n copies of x at pos
// Leaf: ?_M_fill_insert@?$vector@VCFadeInFadeOutBase@@V?$allocator@VCFadeInFadeOutBase@@@std@@@std@@QAEXPAVCFadeInFadeOutBase@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594A73, 217 bytes, `ret 0Ch`.
// Callees (STLport `__fastcall` helpers of this TU, first in ecx, second in edx): __uninitialized_copy(first, last,
// result, const __false_type&) @ 0x00593851 (landed), __uninitialized_fill_n(first, n, x, const __false_type&)
// @ 0x00592FD5 (landed), __copy_backward(first, last, result, const random_access_iterator_tag&, int*) @ 0x005927AB,
// fill(first, last, x) @ 0x0059264A (both `rep movsd` assignments); CFadeInFadeOutBase's copy ctor @ 0x00592D97
// (landed; for `__x_copy`); vector::_M_insert_overflow(position, x, const __false_type&, n, atend) @ 0x00594880
//.
// Callers: 0x00594C0B (the tail jump of insert(pos, n, x)) and 0x00594D2B (resize(n, x) 0x00594CEE), on the
// CTCInventory-TU vector<CFadeInFadeOutBase> resized at 0x00590EAF.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CFADEINFADEOUTBASE_OPEN
#define FABLE_RETAIL_CFADEINFADEOUTBASE_NATURAL_PADDING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#pragma optimize("s", on)
#include "engine/CFadeInFadeOutBase.h"
#include "stlport/fable_containers.h"
template void std::vector<CFadeInFadeOutBase >::_M_fill_insert(CFadeInFadeOutBase*, unsigned int, const CFadeInFadeOutBase&);
