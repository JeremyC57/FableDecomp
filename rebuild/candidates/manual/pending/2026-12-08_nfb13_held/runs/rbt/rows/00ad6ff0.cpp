// std::__copy<QuadricOptimiserInternals::CUniqueVertex*, CUniqueVertex*, int>(first, last, result, random_access_iterator_tag, int*)
//   -- STLport 4.6 _algobase.h random-access __copy over CUniqueVertex records: counted forward copy, returns the advanced result
// Leaf: ??$__copy@PAVCUniqueVertex@QuadricOptimiserInternals@@PAV12@H@std@@YIPAVCUniqueVertex@QuadricOptimiserInternals@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD6FF0, length 91 bytes (+ int3 padding), `ret 0Ch`.
// Callee: the 12-byte member's operator= @ 0x00AD3720 (twice), std::_Rb_tree<unsigned long, ...>::operator= of CIndexList's set.
// Shape: STLport `for (_Distance __n = __last - __first; __n > 0; --__n) { *__result = *__first; ++__first; ++__result; }` (first
//   stepped before result, as retail), the advanced result returned. /Gr TU (__fastcall: first in ecx, last in edx, result + the two
//   tags on the stack). The element's implicit operator= is inlined memberwise: the flag byte through al, then the two out-of-line
//   tree assignments at +4 and +0x10; both pointers step by 0x1C after the calls.
// Name + header port (NFB13 run rbt, F-NFB12-4 / F-NFB11-5): was the made-up ?Copy_SFlaggedTreePair1C_00ad6ff0@@ over local
//   SFlaggedTreePair1C / STree_00ad3720 models. The 28-byte {bool, 12, 12} element is Ego_r.pdb QuadricOptimiserInternals::CUniqueVertex
//   (the same record as the __copy_backward 0x00AD6360 and fill 0x00AD6B50 neighbours); the vector<CUniqueVertex> insert 0x00AD7C20
//   already binds this address by the STLport __copy spelling. Now engine/QuadricOptimiserTypes.h and stlport/fable_containers.h's
//   random-access __copy (Distance = ptrdiff_t = int).
// Label correction: the catalog's `_Copy_backward<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*>` is propagated: this body copies forward.
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#include "engine/QuadricOptimiserTypes.h"

using QuadricOptimiserInternals::CUniqueVertex;

template CUniqueVertex* FABLE_FASTCALL std::__copy<CUniqueVertex*, CUniqueVertex*, int>(CUniqueVertex*, CUniqueVertex*, CUniqueVertex*,
    const std::random_access_iterator_tag&, int*);
