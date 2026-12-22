// std::__uninitialized_copy for std::pair<CCharString, float> -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@VCCharString@@M@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@M@0@PAU10@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FB1C0, 52 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 8`.
// Identity: called by vector<pair<CCharString,float> >::_M_insert_overflow 0x006FC130.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
template std::pair<CCharString, float>* __fastcall std::__uninitialized_copy(std::pair<CCharString, float>*, std::pair<CCharString, float>*, std::pair<CCharString, float>*, const std::__false_type&);
