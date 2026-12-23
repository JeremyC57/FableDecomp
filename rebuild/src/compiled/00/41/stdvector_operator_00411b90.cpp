// std::vector::operator=(const vector& x) -- (vector<pair<float, CSubtitledMessage::CCameraTag>>) STLport copy assignment of the subtitle camera-tag vector: reallocate and copy, assign in place, or assign the overlap and copy-construct the rest
// Leaf: ??4?$vector@VCActionInputControl@@V?$allocator@VCActionInputControl@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00411B90, 321 bytes, thiscall `ret 4`, returns `this`; /O2.
// Identity: stride 0x1C (signed divide by 28: 0x92492493) with the landed out-of-line helpers __uninitialized_copy
//   0x0040FC50 (the placement-copy twin of 0x0040FF80) and __copy 0x0040E9D0 (the counted `rep movsd` assignment loop);
//   same element as _M_insert_overflow 0x004117C0. Eight callers (0x004086B2 .. 0x00431E95: the subtitle def copies).
//   The catalog label "std_vector_assign" is right.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy(first, last, result, const __false_type&) 0x0040FC50 (__fastcall,
//   `ret 8`, twice), free 0x00BFEA14, __copy(first, last, result, const random_access_iterator_tag&, int*) 0x0040E9D0
//   (__fastcall, `ret 0Ch`, twice; the null `_Distance*` push is shared by both branches).
// Shape: STLport 4.x `vector::operator=` verbatim with `_M_allocate_and_copy`, `_M_clear` and `__copy_ptrs` inlined;
//   the trivial `_Destroy` vanishes. Every empty tag is homed on the live `x` argument slot ([esp+18h] / [esp+1Ch]),
//   which VC7.1 does only when the two helpers have same-TU template bodies with the tag unnamed (GOTCHAS 504/667).
// Model: the element as 0x004117C0 (pair<float, CCameraTag> flattened, member-wise user copy constructor, implicit
//   assignment); STLport's three vector words.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CActionInputControl.h"
template std::vector<CActionInputControl>& std::vector<CActionInputControl>::operator=(const std::vector<CActionInputControl>&);
