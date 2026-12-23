// std::__uninitialized_fill_n for QuadricOptimiserInternals::CUniqueVertex -- STLport 4.6
// Leaf: ??$__uninitialized_fill_n@PAVCUniqueVertex@QuadricOptimiserInternals@@IV12@@std@@YIPAVCUniqueVertex@QuadricOptimiserInternals@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD62E0, 65 bytes, __fastcall (ecx = first, edx = n), `ret 8` (x, the tag).
//   bytes); callers 0x00AD6BAA, 0x00AD7D1A, 0x00AD7F4D (vector<CUniqueVertex> fill / insert paths).
// Callees: the set<unsigned long> (_Rb_tree) copy constructor 0x00AD3A10 (twice per element, the two CIndexList
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_RETAIL_STLP_SET_COPY                         // 0x00AD3A10 is called
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#include "stlport/fable_containers.h"
#include "engine/QuadricOptimiserTypes.h"
template QuadricOptimiserInternals::CUniqueVertex* __fastcall std::__uninitialized_fill_n(QuadricOptimiserInternals::CUniqueVertex*, unsigned int, const QuadricOptimiserInternals::CUniqueVertex&, const std::__false_type&);
