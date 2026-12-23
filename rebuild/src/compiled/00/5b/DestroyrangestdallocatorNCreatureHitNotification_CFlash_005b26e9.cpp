// std::__destroy_aux<CDefPointer<const CThingBaseDef>*>(first, last, __false_type) -- STLport 4.6: destroy a range of definition pointers
// Leaf: ??$__destroy_aux@PAV?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@YIXPAV?$CDefPointer@$$CBVCThingBaseDef@@@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B26E9, 29 bytes, __fastcall (first in ecx, last in edx), `ret 4`, size TU.
// Identity: the landed vector members 0x005B31EC (_M_clear) and 0x00721150 (operator=) of vector<CDefPointer<const CThingBaseDef> > and 0x0071D940, 0x0076BF80 bind
//   this name here. Each element goes through its deleting destructor 0x005B1B5E (??_G?$CDefPointer@$$CBVCThingBaseDef@@) with flags 0.
// Was the stand-in _Destroy_range_CFlash (propagated label NCreatureHitNotification::CFlash).
// Form: the landed 0x005F939F with the other element type (the same 29 bytes apart from the call target).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
namespace std {
template void __destroy_aux<CDefPointer<const CThingBaseDef>*>(CDefPointer<const CThingBaseDef>*, CDefPointer<const CThingBaseDef>*, const __false_type&);
}
