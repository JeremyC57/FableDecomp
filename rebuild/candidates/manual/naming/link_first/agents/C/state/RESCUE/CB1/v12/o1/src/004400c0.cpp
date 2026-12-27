// std::__uninitialized_copy<CEnginePrimitiveHandle*, CEnginePrimitiveHandle*> -- copies the primitive handles of a range into raw memory, returns the end
// Leaf: ??$__uninitialized_copy@PAVCEnginePrimitiveHandle@@PAV1@@std@@YIPAVCEnginePrimitiveHandle@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004400C0, __fastcall, `ret 8`; six call sites, two of them in _M_insert_overflow 0x004413C0.
// The element is CEnginePrimitiveHandle: its copy constructor is expanded (class table 0x0122F598, then the counted pointer with its count).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"

template CEnginePrimitiveHandle* std::__uninitialized_copy<CEnginePrimitiveHandle*,CEnginePrimitiveHandle*>(CEnginePrimitiveHandle*, CEnginePrimitiveHandle*, CEnginePrimitiveHandle*, const std::__false_type&);

namespace {
// Fidelity: scaffolding, not retail (never called). As in 0x0041BE50: a handle that is built and destroyed makes the unit's copies of the handle's inline functions (Clear 0x0041BE70,
// the deleting destructor 0x0041C500) the ones of Fable.exe.
void UseHandle() { CEnginePrimitiveHandle handle; }
}
