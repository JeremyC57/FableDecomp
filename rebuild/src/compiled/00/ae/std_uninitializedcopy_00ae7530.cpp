// std::__uninitialized_copy(const C3DGroup2* first, const C3DGroup2* last, C3DGroup2* result, const std::__false_type&) -- STLport 4.6 _uninitialized.h: copy-constructs [first, last) into the raw storage at result and returns its end
// Leaf: ??$__uninitialized_copy@PBVC3DGroup2@@PAV1@@std@@YIPAVC3DGroup2@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE7530, 54 bytes, __fastcall, `ret 8`.
// Callees: vector<C3DVertexBlend2>'s copy constructor 0x00AE5D80, from the implicit copy constructor of C3DGroup2. Callers: vector<C3DGroup2>::operator= and its _M_allocate_and_copy.
// Form: the shared container's template, instantiated; its sister for `C3DGroup2*` is 0x00AE7480.
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY           // 0x00AE5D80
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_C3DGROUP2
#include "stlport/fable_containers.h"
#include "engine/C3DGroup2.h"
template C3DGroup2* std::__uninitialized_copy<const C3DGroup2*, C3DGroup2*>(const C3DGroup2*, const C3DGroup2*, C3DGroup2*, const std::__false_type&);
