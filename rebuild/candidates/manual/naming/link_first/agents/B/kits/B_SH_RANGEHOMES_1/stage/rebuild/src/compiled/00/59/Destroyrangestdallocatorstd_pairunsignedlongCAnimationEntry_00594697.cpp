// std::__destroy_aux<pair<long, CDefPointer<const CContextSensitiveItemDef> >*>(first, last, const __false_type&) -- STLport 4.6 range destructor: destroy each 8-byte element
// Leaf: ??$__destroy_aux@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@@std@@YIXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594697, `__fastcall`, `ret 4`; size TU
// Identity: calls ~pair 0x005930F3 of exactly this pair; its callers 0x00594BE8 and 0x00594C10 are the destructor and _M_clear of the pair's vector.
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x004DBE58.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CContextSensitiveItemDef;
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > CLongAndItemDef;

template void __fastcall std::__destroy_aux<CLongAndItemDef*>(CLongAndItemDef*, CLongAndItemDef*, const std::__false_type&);
