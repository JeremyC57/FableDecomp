// std::_Destroy<CBlurredAttitudesDef*>(first, last) -- STLport 4.6: runs the virtual destructor of every element in [first, last).
// Leaf: ??$_Destroy@PAVCBlurredAttitudesDef@@@std@@YIXPAVCBlurredAttitudesDef@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067B7B0, 34 bytes, `__fastcall`, plain `ret`. Element: 0x48 bytes, destructor in slot 0.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (as row 0x006F2B00).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CBlurredAttitudesDef.h"
template void __fastcall std::_Destroy<CBlurredAttitudesDef*>(CBlurredAttitudesDef*, CBlurredAttitudesDef*);
