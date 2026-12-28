// std::__uninitialized_copy(CScriptThing* first, CScriptThing* last, CScriptThing* result, const __false_type&) -- STLport 4.6: placement-copy a range of 12-byte script-thing handles
// Leaf: ??$__uninitialized_copy@PAVCScriptThing@@PAV1@@std@@YIPAVCScriptThing@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008AC140, 58 bytes, `ret 8`. The implicit copy constructor is inline: the vtable store, then PImp's counted copy.
// Callers: vector<CScriptThing>::reserve 0x008ACD30 and _M_insert_overflow 0x008AD5F0.
// B_SH_FIND_LONG (2026-12-22): explicit instantiation of the shared stlport/fable_containers.h template. Bytes unchanged.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
// Fidelity: scaffolding, not retail. In Fable.exe's object other functions destroyed a thing before this one; here this helper does.
namespace {
void DestroyThing(CScriptThing* thing) { thing->CScriptThing::~CScriptThing(); }
}
template CScriptThing* __fastcall std::__uninitialized_copy(CScriptThing*, CScriptThing*, CScriptThing*, const std::__false_type&);
