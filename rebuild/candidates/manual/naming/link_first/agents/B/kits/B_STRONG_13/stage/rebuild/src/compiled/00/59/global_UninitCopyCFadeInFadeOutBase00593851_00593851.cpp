// std::__uninitialized_copy for CFadeInFadeOutBase -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAVCFadeInFadeOutBase@@PAV1@@std@@YIPAVCFadeInFadeOutBase@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00593851, oracle length 43 bytes.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CFADEINFADEOUTBASE_OPEN
#define FABLE_RETAIL_CFADEINFADEOUTBASE_NATURAL_PADDING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#pragma optimize("s", on)
#include "engine/CFadeInFadeOutBase.h"
#include "stlport/fable_containers.h"
template CFadeInFadeOutBase* __fastcall std::__uninitialized_copy(CFadeInFadeOutBase*, CFadeInFadeOutBase*, CFadeInFadeOutBase*, const std::__false_type&);
