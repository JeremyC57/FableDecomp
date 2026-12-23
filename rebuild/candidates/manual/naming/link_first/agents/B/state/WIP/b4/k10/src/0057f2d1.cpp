// std::__uninitialized_fill_n for CHeroMarriageInfo -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAVCHeroMarriageInfo@@IV1@@std@@YIPAVCHeroMarriageInfo@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057F2D1, oracle length 38 bytes.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR_BODY
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
template CHeroMarriageInfo* __fastcall std::__uninitialized_fill_n(CHeroMarriageInfo*, unsigned int, const CHeroMarriageInfo&, const std::__false_type&);
