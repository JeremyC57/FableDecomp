// std::__uninitialized_copy for CRandomAppearanceMorph::CBodyPartMesh -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAVCBodyPartMesh@CRandomAppearanceMorph@@PAV12@@std@@YIPAVCBodyPartMesh@CRandomAppearanceMorph@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086D870, length 66 bytes (+14 int3 pad), `ret 8`.
// Callers: 0x0086E418 / 0x0086E47D (landed vector insert-grow 0x0086E3B0) and 0x0086E656 / 0x0086E6B0 (landed resize
//   0x0086E5C0, catalog "Resize_CSharerParserEntry_24byte").
// Callees: the out-of-line vector copy constructor @ 0x00673E10 (catalog "std::vector_CopyRange").
// Identity: the catalog label `_Uninit_copy<_Vector_const_iterator<..unsigned int..>, ...>` is propagated. The tail copy
//   pattern -- a 12-byte vector copied out of line at +8, the byte at +0x14 skipped, the byte at +0x15 copied -- is a
//   retail CVectorMap (vector base 12 bytes, empty Compare +0x0C, bool Dirty +0x0D; GOTCHAS 00a85360 / 00a85740) at +8.
//   The two leading words and the map's key/value types are not named by a landed relative -- descriptive names.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
typedef CRandomAppearanceMorph::CBodyPartMesh TElement;
template TElement* std::__uninitialized_copy<TElement*,TElement*>(TElement*, TElement*, TElement*, const std::__false_type&);
