// std::vector<CRGBColour>::operator=(const vector&) -- STLport 4.6 _vector.c: reallocate when the source outgrows the capacity, else copy over the live elements and construct the tail; returns *this
// Leaf: ??4?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045BAAA, 229 bytes, thiscall, `ret 4`; size TU
// Identity: def copies call it for their colour vectors (0x0046CE2D five times, 0x0045A159, 0x0082CAC0, 0x0082CD00).
// Callees: _Construct<CRGBColour, CRGBColour> 0x0045BB8F, _M_allocate_and_copy 0x0045BBC5 and _M_clear 0x0045BBB7, both out of line.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type; it was a vector template of its own.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CRGBColour.h"
template std::vector<CRGBColour>& std::vector<CRGBColour>::operator=(const std::vector<CRGBColour>&);
