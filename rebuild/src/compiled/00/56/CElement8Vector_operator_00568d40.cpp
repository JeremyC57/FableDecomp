// Leaf: ??4?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// CElement8Vector::operator=(const CElement8Vector&) -- STLport vector of a 8-byte non-POD element: copy assignment
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00568D40, 242 bytes (incl. int3 padding); callers 0x0056388B.
// The catalog label "CCombatWheel::operator=" is propagated; the 8-byte element type is unconfirmed (callee labels are propagated: CSkeletalMorph / CSpeechFrame).
// Callees (LTCG register conventions, so declared __fastcall): __uninitialized_copy 0x005654B0,
//   __copy(first, last, result, const random_access_iterator_tag&, int*) 0x00565A90, _Destroy range 0x005684A0,
//   _M_clear 0x00568A90, malloc 0x00BFEA0E (STLport __malloc_alloc::allocate).
// Shape: STLport `vector::operator=` with `_M_allocate_and_copy` inlined (`n ? malloc(n*8) : 0`, then the
// out-of-line uninitialized copy); `__copy_ptrs(..., __false_type)` is inlined down to the __copy call with a
// default-constructed random_access_iterator_tag and a null distance pointer. VC7.1 tail-duplicates the final
// `_M_finish = _M_start + n; return *this;` into every branch; the empty tag objects live in the dead
// argument slot. The tags need a user-declared empty constructor: value-initialising a POD empty struct
// (`__false_type()`) stores a zero byte and costs its own frame slot.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"

template std::vector<std::pair<float, CWideString> >& std::vector<std::pair<float, CWideString> >::operator=(const std::vector<std::pair<float, CWideString> >&);
