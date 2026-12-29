// std::__uninitialized_copy(CIntelligentPointer<CThingObject >* first, CIntelligentPointer<CThingObject >* last, CIntelligentPointer<CThingObject >* result, const __false_type&) -- copy-construct [first, last) into raw storage at result, return the end of the constructed range
// Leaf: ??$__uninitialized_copy@PAV?$CIntelligentPointer@VCThingObject@@@@PAV1@@std@@YIPAV?$CIntelligentPointer@VCThingObject@@@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B8380, 66 bytes (+int3 pad to 80), `__fastcall` `ret 8`.
// Identity (proven): STLport 4.6 `__uninitialized_copy<_InputIter, _ForwardIter>(first, last, result, const __false_type&)` for
//   _InputIter = CIntelligentPointer<CThingObject >*, _ForwardIter = CIntelligentPointer<CThingObject >*. Element: the vtable the body stores, 0x0125A858, is RTTI
//   .?AV?$CIntelligentPointer@VCThingObject@@@@. Source constness: its callers 0x007B99E0 (_M_insert_overflow: _M_start..pos, `mov ecx,[edi]`) and 0x007B9B40 (range insert moving the existing tail) pass non-const pointers.
//   Family H001 (7 byte-identical bodies; retail has no identical-code folding, so each address is exactly one instantiation).
//   The manifest label "_Uninit_copy<_Vector_const_iterator<_Vector_val<unsigned int> > ...>" is a propagated Dinkumware spelling.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90.
// Shape: /Gr template (first in ecx, last in edx, result and the tag reference on the stack). Placement new null-tests each
//   destination; CIntelligentPointer's user copy constructor is inline: the base ctor, the vtable store, then
//   SetPItem(other.GetPItem()).
// Model: the shared stlport/fable_containers.h (__fastcall, out of line) and engine/CIntelligentPointer.h; explicit instantiation.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33   // ??_G 0x0065D7BA is size code
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingObject;
typedef CIntelligentPointer<CThingObject> Ptr;
template Ptr* __fastcall std::__uninitialized_copy<Ptr*, Ptr*>(Ptr*, Ptr*, Ptr*, const std::__false_type&);
