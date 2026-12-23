// std::vector<CRGBColour>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@IAEXPAVCRGBColour@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046916B, 210 bytes, thiscall `ret 14h`; size TU with a frame pointer.
// Identity (proven): its one caller is _M_fill_insert 0x00469012 of the same vector.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, std::_Construct<CRGBColour, CRGBColour> 0x0045BB8F, out of line.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CRGBColour.h; it had a vector of its own.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CRGBColour.h"
template void std::vector<CRGBColour>::_M_insert_overflow(CRGBColour*, const CRGBColour&, const std::__false_type&, unsigned int, bool);
