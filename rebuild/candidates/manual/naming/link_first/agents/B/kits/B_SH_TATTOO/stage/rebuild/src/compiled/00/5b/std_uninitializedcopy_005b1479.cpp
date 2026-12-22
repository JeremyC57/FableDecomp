// std::__uninitialized_copy(CDefPointer<const CThingBaseDef>* first, CDefPointer<const CThingBaseDef>* last, CDefPointer<const CThingBaseDef>* result, const __false_type&) -- copy-construct add-ref'd def pointers into raw storage, return the end
// Leaf: ??$__uninitialized_copy@PAV?$CDefPointer@$$CBVCThingBaseDef@@@@PAV1@@std@@YIPAV?$CDefPointer@$$CBVCThingBaseDef@@@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B1479, 38 bytes, `__fastcall` (first ecx, last edx, result and the tag on the stack), `ret 8`.
// Identity (proven): bound ??$__uninitialized_copy@PAV?$CDefPointer@$$CBVCThingBaseDef@@@@PAV1@@std@@... from the landed vector<CDefPointer<const CThingBaseDef> >::_M_fill_insert 0x0076B950; its other caller is the landed vector<CDefPointer<const CThingBaseDef> >::_M_insert_overflow 0x005B3275 (mutable prefix / suffix ranges).
// Shape (family M151, representative 0x005B1479): STLport `for (; first != last; ++first, ++cur) _Construct(&*cur, *first);`
//   -- the placement-new null test, then CDefPointer's copy (store, null test, `inc [obj+4]`); the element model is the landed
//   uninitialized_fill_n<CDefPointer<const CThingBaseDef>*> 0x007688B0's. Size TU (no loop alignment).
// B_SH_TATTOO (2026-12-22): compiled from the shared STLport header as an explicit instantiation (name and bytes unchanged); the row-local models the notes above mention are gone.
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
