// _global::CopyBackward_CElementC_00515320_00a74d90(CElementC_00515320* first, CElementC_00515320* last, CElementC_00515320* result, SRandomAccessIteratorTag, long*) -- SGI __copy_backward over 0xC-byte elements with an out-of-line operator=: counted backward copy, returns the moved-back result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A74D90, length 66 bytes, `ret 0Ch`.
// Callee: the element operator= @ 0x00515320 (catalog "std::vector<C2DLineF>::operator=" (a 12-byte vector assignment); thiscall, source pushed).
// Shape: the landed 0x00517430 / 0x0086E770 family: SGI-STL `__copy_backward(first, last, result,
// random_access_iterator_tag, Distance*)` -- `for (n = last - first; n > 0; --n) *--result = *--last;`, the moved-back
// result returned. /Gr TU (__fastcall: first in ecx, last in edx, result + the two tags on the stack). The element count
// is the reciprocal-multiply division of the byte distance by 0xC.
// Label correction: the catalog's `_Copy_backward<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*>` is propagated;
// the element is modelled by its size and assignment operator.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a74d90 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__copy_backward@PAV?$CArray@VC2DLineF@@@@PAV1@H@std@@YIPAV?$CArray@VC2DLineF@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "engine/C2DLineF.h"
#include "engine/CArray.h"

template CArray<C2DLineF>* std::__copy_backward(CArray<C2DLineF>*, CArray<C2DLineF>*, CArray<C2DLineF>*, const std::random_access_iterator_tag&, int*);
