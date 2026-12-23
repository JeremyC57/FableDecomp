// std::__uninitialized_copy for std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@PAU12@@std@@YIPAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBA3E0, length 62 bytes (+ int3 padding), `ret 8`.
// Callers: the landed CActiveEntityScriptVector::_M_insert_overflow @ 0x00CBC850 (calls @ 0x00CBC89B / 0x00CBC8FC: copy the
//   head and the tail of the old block), which names this callee "__uninitialized_copy 0x00CBA3E0".
// Callees: none (the element copy is fully inline).
// Layout (from the landed caller): pair<unsigned __int64 key, CCountedPointer<CActiveEntityScriptBase>> = 16 bytes:
//   key low +0x0, key high +0x4, CCountedPointer {Data +0x8, Info +0xC}; the shared count block keeps its count as word 0.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CActiveEntityScriptBase;
typedef std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TElement;
template TElement* __fastcall std::__uninitialized_copy<TElement*,TElement*>(TElement*, TElement*, TElement*, const std::__false_type&);
