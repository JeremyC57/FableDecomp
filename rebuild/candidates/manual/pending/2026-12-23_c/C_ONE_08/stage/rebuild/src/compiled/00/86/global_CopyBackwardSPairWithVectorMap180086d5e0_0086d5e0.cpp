// std::__copy_backward over the body part meshes
// Leaf: ??$__copy_backward@PAVCBodyPartMesh@CRandomAppearanceMorph@@PAV12@H@std@@YIPAVCBodyPartMesh@CRandomAppearanceMorph@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086D5E0, length 88 bytes, `ret 0Ch`.
// Callees: the 12-byte vector's operator= @ 0x006741E0 (catalog "Vector_Assign").
// Shape: SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)` -- `for (n = last - first;
// n > 0; --n) *--result = *--last;`, the moved-back result returned (landed 0x00517430 family). /Gr TU (__fastcall: first
// in ecx, last in edx, result + the two tags on the stack, `ret 0Ch`). The element's implicit operator= is inlined
// memberwise: the two words, the CVectorMap (its vector through the out-of-line assignment at +8, the empty comparator byte +0x14 copies nothing, the Dirty flag +0x15 -- scheduled after the `dec ebx`).
// Label correction: the catalog's `_Copy_backward<CSharerParserOutputToDebugContextMapper::CEntry*>` is propagated; member names are descriptive.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
typedef CRandomAppearanceMorph::CBodyPartMesh TElem;
template TElem* __fastcall std::__copy_backward(TElem*, TElem*, TElem*, const std::random_access_iterator_tag&, int*);
