// std::__copy_backward<QuadricOptimiserInternals::CUniqueVertex*, CUniqueVertex*, int>(first, last, result, random_access_iterator_tag, int*)
//   -- STLport 4.6 _algobase.h random-access copy_backward over CUniqueVertex records
// Leaf: ??$__copy_backward@PAVCUniqueVertex@QuadricOptimiserInternals@@PAV12@H@std@@YIPAVCUniqueVertex@QuadricOptimiserInternals@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD6360, length 93 bytes, `ret 0Ch`.
// Callees: the 12-byte member's operator= @ 0x00AD3720 (twice; catalog "LTextTreeWalkThrough_CopyAssign").
// Shape: SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)` -- `for (n = last - first;
// n > 0; --n) *--result = *--last;`, the moved-back result returned (landed 0x00517430 family). /Gr TU (__fastcall: first
// in ecx, last in edx, result + the two tags on the stack, `ret 0Ch`). The element's implicit operator= is inlined
// memberwise: the leading byte through al (stored after the first `lea` pair), then the two out-of-line member assignments at +4 and +0x10.
// Name + header port (NFB13 run rbt, F-NFB12-4 / F-NFB11-5): was the made-up ?CopyBackward_SFlaggedTreePair1C_00ad6360@@ over local
//   SFlaggedTreePair1C / STree_00ad3720 models. The 28-byte {bool, 12, 12} element is Ego_r.pdb QuadricOptimiserInternals::CUniqueVertex
//   (the same record and the same 0x00AD3720 tree operator= as fill 0x00AD6B50, same TU); now engine/QuadricOptimiserTypes.h and
//   STLport's __copy_backward (FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD + _PASS22_COPY_BACKWARD_FASTCALL; Distance = ptrdiff_t = int).
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#include "engine/QuadricOptimiserTypes.h"

using QuadricOptimiserInternals::CUniqueVertex;

template CUniqueVertex* FABLE_FASTCALL std::__copy_backward<CUniqueVertex*, CUniqueVertex*, int>(CUniqueVertex*, CUniqueVertex*, CUniqueVertex*,
    const std::random_access_iterator_tag&, int*);
