// std::__uninitialized_copy<CInputEvent*, CInputEvent*>(first, last, result, const __false_type&) -- STLport 4.6 _uninitialized.h: placement copy-construct [first, last) of 52-byte input events into raw storage at result (out-of-line copy constructor), return the end.
// Leaf: ??$__uninitialized_copy@PAVCInputEvent@@PAV1@@std@@YIPAVCInputEvent@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F64A0, 46 bytes, __fastcall (first ecx, last edx), ret 8. RELOCATION_MATCH; out of line through the header's existing
//   FABLE_STLP_OUTOFLINE_UNINIT_COPY opt-in (no per-row flag). Opt-ins as the sibling landed row 0x009F65B0 (the const-first instance of the same TU).
// Identity: spelt as its caller vector<CInputEvent>::_M_insert_overflow 0x009F6AC0 binds it (reloc_bindings); 3 / 3 shared COMDATs comdat_cmp IDENTICAL to
//   0x009F6AC0. Element engine/CInputEvent.h (FABLE_RETAIL_CINPUTEVENT_COPY: the out-of-line copy constructor 0x009E4850). Self respell onto the shared headers.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CINPUTEVENT_COPY
#include "stlport/fable_containers.h"
#include "engine/CInputEvent.h"
template CInputEvent * __fastcall std::__uninitialized_copy<CInputEvent *, CInputEvent *>(CInputEvent *, CInputEvent *, CInputEvent *, std::__false_type const &);
