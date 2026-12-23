// std::vector<CRGBColour>::_M_fill_insert(position, n, x) -- STLport 4.6 _vector.c: insert n copies of x at position: slide the tail inside the spare room, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@QAEXPAVCRGBColour@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00469012, 311 bytes, thiscall `ret 0Ch`; size TU with a frame pointer.
// Identity (proven): the landed 0x00468FA5 calls it under this name.
// Callees: std::_Construct<CRGBColour, CRGBColour> 0x0045BB8F, uninitialized_fill_n 0x00469149, _M_insert_overflow 0x0046916B.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CRGBColour.h; it had a vector of its own.
//   Retail expands the backward copy of the tail in this size TU, and the shared header has no opt-in for that, so the row has the inline specialization of STLport's helper below.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_CRGBCOLOUR_FORCEINLINE_COPY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CRGBColour.h"
namespace std {
template<> FABLE_FORCEINLINE CRGBColour* __copy_backward_ptrs(CRGBColour* first, CRGBColour* last, CRGBColour* result, const __false_type&)
{
    for (int n = last - first; n > 0; --n) *--result = *--last;
    return result;
}
}
template void std::vector<CRGBColour>::_M_fill_insert(CRGBColour*, unsigned int, const CRGBColour&);
