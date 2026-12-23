// std::__uninitialized_copy for QuadricOptimiserInternals::CUniqueVertex -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PAVCUniqueVertex@QuadricOptimiserInternals@@PAV12@@std@@YIPAVCUniqueVertex@QuadricOptimiserInternals@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD6AE0, length 69 bytes, `ret 8`.
// Callers: 0x00AD7CD7 / 0x00AD7D36 (insert-fill 0x00AD7C70) and 0x00AD7F16 / 0x00AD7F6D (the landed
// Callees: the out-of-line STLport set/tree copy constructor @ 0x00AD3A10 (twice; catalog "TreeNode_CopyConstructor").
//   landed caller: Flag byte +0x00, set A +0x04, set B +0x10 (retail 12-byte tree: header, count, compare); 28 bytes.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_RETAIL_STLP_SET_COPY                         // 0x00AD3A10 is called
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#include "stlport/fable_containers.h"
#include "engine/QuadricOptimiserTypes.h"
template QuadricOptimiserInternals::CUniqueVertex* __fastcall std::__uninitialized_copy(QuadricOptimiserInternals::CUniqueVertex*, QuadricOptimiserInternals::CUniqueVertex*, QuadricOptimiserInternals::CUniqueVertex*, const std::__false_type&);
