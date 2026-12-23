// std::__copy_backward for CHeroMarriageInfo -- STLport 4.6: copy [first, last) so that it ends at result
// Leaf: ??$__copy_backward@PAVCHeroMarriageInfo@@PAV1@H@std@@YIPAVCHeroMarriageInfo@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F338, 51 bytes, __fastcall (first ecx, last edx) `ret 0Ch`. Called by the
//   CHeroMarriageInfo vector's range insert (0x00580928) and 0x0057F97D (see 0x0057F29E for the retail vector).
//   The catalog "_Copy_backward<CHeroMarriageInfo*,...>" names the element correctly; the spelling is STLport's.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR_BODY
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
template CHeroMarriageInfo* __fastcall std::__copy_backward(CHeroMarriageInfo*, CHeroMarriageInfo*, CHeroMarriageInfo*, const std::random_access_iterator_tag&, int*);
