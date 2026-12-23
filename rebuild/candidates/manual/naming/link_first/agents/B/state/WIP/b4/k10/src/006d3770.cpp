// std::__uninitialized_copy for std::pair<CCharString, long> -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@VCCharString@@J@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@J@0@PAU10@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D3770, 52 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 8`.
// Identity: caller 006d4680 std::vector<pair<CCharString,long> >::reserve; callee 0099ec30 CCharString::CCharString; binder ??$__uninitialized_copy@PAU?$pair@VCCharString@@J@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@J@0@PAU10@00ABU__false_type@0@@Z
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
template std::pair<CCharString, long>* __fastcall std::__uninitialized_copy(std::pair<CCharString, long>*, std::pair<CCharString, long>*, std::pair<CCharString, long>*, const std::__false_type&);
