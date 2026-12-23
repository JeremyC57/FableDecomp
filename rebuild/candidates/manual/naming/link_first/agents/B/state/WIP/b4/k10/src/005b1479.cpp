// std::__uninitialized_copy for CDefPointer<const CThingBaseDef> -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAV?$CDefPointer@$$CBVCThingBaseDef@@@@PAV1@@std@@YIPAV?$CDefPointer@$$CBVCThingBaseDef@@@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B1479, 38 bytes, `__fastcall` (first ecx, last edx, result and the tag on the stack), `ret 8`.
// Identity (proven): bound ??$__uninitialized_copy@PAV?$CDefPointer@$$CBVCThingBaseDef@@@@PAV1@@std@@... from the landed vector<CDefPointer<const CThingBaseDef> >::_M_fill_insert 0x0076B950; its other caller is the landed vector<CDefPointer<const CThingBaseDef> >::_M_insert_overflow 0x005B3275 (mutable prefix / suffix ranges).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#pragma optimize("s", on)
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CThingBaseDef;
template CDefPointer<const CThingBaseDef>* __fastcall std::__uninitialized_copy(CDefPointer<const CThingBaseDef>*, CDefPointer<const CThingBaseDef>*, CDefPointer<const CThingBaseDef>*, const std::__false_type&);
