// std::fill for CHeroMarriageInfo -- STLport 4.6: assign x to every element of [first, last)
// Leaf: ??$fill@PAVCHeroMarriageInfo@@V1@@std@@YIXPAVCHeroMarriageInfo@@0ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F279, 31 bytes, __fastcall (first ecx, last edx) `ret 4`. Called by the
//   CHeroMarriageInfo vector's range insert (0x00580928; see 0x0057F29E for the retail vector). The catalog
//   "_Fill<CHeroMarriageInfo*,...>" names the element; the spelling is STLport's `fill`.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR_BODY
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
template void __fastcall std::fill(CHeroMarriageInfo*, CHeroMarriageInfo*, const CHeroMarriageInfo&);
