// std::__uninitialized_copy for std::pair<CCharString, CCharString> -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@VCCharString@@V1@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@V1@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076F700, length 58 bytes, `ret 8`.
// Element: pair<CCharString, CCharString> (8 bytes): STLport's pair copy constructor runs the two out-of-line string
// copies (`push esi ; mov ecx,edi` then the +4 pair). Caller: 0x007704A0 (vector insert/reallocation).
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
template std::pair<CCharString, CCharString>* __fastcall std::__uninitialized_copy(std::pair<CCharString, CCharString>*, std::pair<CCharString, CCharString>*, std::pair<CCharString, CCharString>*, const std::__false_type&);
