// std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>::operator=(const vector& x) -- STLport assignment: reallocate-and-copy
// Leaf: ??4?$vector@UCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@V?$allocator@UCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00888EE0, 281 bytes, thiscall, `ret 4`, returns this.
// Identity: the element is the member at +8 of the 48-byte CEnvironmentThemePriorityStackEntry copied by 0x00889650 / 0x008893D0 / 0x008895F0
//   (Ego_r.pdb: Themes, CArray<CThemeWeight>; the array's own assignment is implicit); the landed siblings of the same vector
//   (0x00889010, 0x006B56F0) name the element. Was the stand-in SElement12. 0x00889290 wraps it and has no caller.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the STLport malloc allocator), __uninitialized_copy(first, last, result,
//   const __false_type&) 0x006B56F0 (placement-copy loop, folded with other 12-byte instantiations) and __copy(first,
//   last, result, const random_access_iterator_tag&, int*) 0x00885ED0 (landed) -- out of line, /Gr `__fastcall`.
// Shape: STLport `vector::operator=` verbatim with _M_allocate_and_copy / _M_clear / __copy_ptrs / _Destroy inlined; the
//   element's destructor is trivial, so both _Destroy loops vanish (no __destroy_aux call). x._M_finish parked in the
//   `push ecx` frame word, the empty tags homed in x's dead argument slot (same-TU noinline stand-ins), the `push 0`
//   distance pointer of the two __copy calls hoisted above the `size() >= xlen` branch.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_THEMEWEIGHT_ACCESS
#include "stlport/fable_containers.h"
#include "engine/CEnvironmentThemePriorityStackEntry.h"

template std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>&
std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>::operator=(
    const std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>&);
