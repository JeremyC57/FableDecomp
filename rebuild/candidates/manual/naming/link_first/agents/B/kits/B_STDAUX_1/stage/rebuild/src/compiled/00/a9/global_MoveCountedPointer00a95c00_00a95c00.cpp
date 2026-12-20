// std::__copy(CCountedPointer<C3DGroup2>* first, last, result, const random_access_iterator_tag&, int*) -- STLport counted forward copy of a group-pointer range: each step the inline CCountedPointer::operator= (release the old count block, adopt and bump the source's), returns the advanced result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A95C00, oracle length 115 bytes.
// Leaf: ??$__copy@PAV?$CCountedPointer@VC3DGroup2@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VC3DGroup2@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Identity: STLport 4.6 _algobase.h random-access __copy, /Gr convention (first in ecx, last in edx, `ret 0Ch`). Callers
//   0x00A90D60 (emits the same pick-any COMDAT) and 0x00A985A0 (calls it) bind
//   ??$__copy@PAV?$CCountedPointer@VC3DGroup2@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VC3DGroup2@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z.
// Port (B_STDAUX_1): the row-local CCountedPointer model is gone; engine/CCountedPointer.h (FABLE_RETAIL_CCOUNTEDPOINTER, the
//   RELEASEDATA assignment its callers use) + stlport/fable_containers.h, one explicit instantiation (pick-any, comdat_cmp IDENTICAL
//   to 0x00A90D60's copy).
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class C3DGroup2;

template CCountedPointer<C3DGroup2>* FABLE_FASTCALL std::__copy<CCountedPointer<C3DGroup2>*, CCountedPointer<C3DGroup2>*, int>(
    CCountedPointer<C3DGroup2>*, CCountedPointer<C3DGroup2>*, CCountedPointer<C3DGroup2>*, const std::random_access_iterator_tag&, int*);
