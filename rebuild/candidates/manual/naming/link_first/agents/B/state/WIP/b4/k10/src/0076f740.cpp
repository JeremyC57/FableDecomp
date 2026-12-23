// std::__uninitialized_fill_n for std::pair<CCharString, CCharString> -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@VCCharString@@V1@@std@@IU12@@std@@YIPAU?$pair@VCCharString@@V1@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076F740, 54 bytes (+ int3 padding), /Gr `__fastcall` (first in ecx -> esi,
//   n in edx -> edi, &x and the empty tag on the stack: `ret 8`).
// Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (twice per element: first at +0, second at +4).
// Caller: vector<pair<CCharString,CCharString> >::_M_insert_overflow @ 0x007704A0 (the fill_len != 1 arm), so the element
//   is the 8-byte pair of two CCharStrings. The catalog label `_Fill_n<unsigned long*,unsigned int,unsigned long>` is
//   propagated; the body is STLport `__uninitialized_fill_n` (non-POD path).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
template std::pair<CCharString, CCharString>* __fastcall std::__uninitialized_fill_n(std::pair<CCharString, CCharString>*, unsigned int, const std::pair<CCharString, CCharString>&, const std::__false_type&);
