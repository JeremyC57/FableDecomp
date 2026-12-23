// std::vector<CHeroMarriageInfo >::_M_fill_insert -- STLport 4.6: insert n copies of x at pos
// Leaf: ?_M_fill_insert@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEXPAVCHeroMarriageInfo@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00580928, 227 bytes, `ret 0Ch`.
// Callees (STLport `__fastcall` helpers of this TU, first in ecx, second in edx): __uninitialized_copy(first, last,
// result, const __false_type&) @ 0x0057F24E (landed), __uninitialized_fill_n(first, n, x, const __false_type&)
// @ 0x0057F2D1 (landed), __copy_backward(first, last, result, const random_access_iterator_tag&, int*) @ 0x0057F338,
// fill(first, last, x) @ 0x0057F279; CHeroMarriageInfo's copy ctor @ 0x0057A3A2 (for `__x_copy`);
// vector::_M_insert_overflow(position, x, const __false_type&, n, atend) @ 0x0058044A.
// Callers: 0x0058109A (the tail jump of insert(pos, n, x)) and 0x0058122F (the landed resize 0x005811F1 names this
// address as its Insert); 24-byte CHeroMarriageInfo records of the CTCHeroStats TU.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR_BODY
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
template void std::vector<CHeroMarriageInfo >::_M_fill_insert(CHeroMarriageInfo*, unsigned int, const CHeroMarriageInfo&);
