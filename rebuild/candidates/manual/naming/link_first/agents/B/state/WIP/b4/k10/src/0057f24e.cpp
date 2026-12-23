// std::__uninitialized_copy for CHeroMarriageInfo -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAVCHeroMarriageInfo@@PAV1@@std@@YIPAVCHeroMarriageInfo@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057F24E, oracle length 43 bytes.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR_BODY
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
template CHeroMarriageInfo* __fastcall std::__uninitialized_copy(CHeroMarriageInfo*, CHeroMarriageInfo*, CHeroMarriageInfo*, const std::__false_type&);
