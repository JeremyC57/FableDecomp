// std::__uninitialized_fill_n for std::pair<CCharString, long> -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@VCCharString@@J@std@@IU12@@std@@YIPAU?$pair@VCCharString@@J@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D37B0, oracle length 48 bytes.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
template std::pair<CCharString, long>* __fastcall std::__uninitialized_fill_n(std::pair<CCharString, long>*, unsigned int, const std::pair<CCharString, long>&, const std::__false_type&);
