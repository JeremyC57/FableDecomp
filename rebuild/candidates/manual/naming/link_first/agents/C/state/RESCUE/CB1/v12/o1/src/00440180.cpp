// std::uninitialized_fill_n<CEnginePrimitiveHandle*, unsigned int, CEnginePrimitiveHandle> -- copies one primitive handle into n places, returns the end
// Leaf: ??$uninitialized_fill_n@PAVCEnginePrimitiveHandle@@IV1@@std@@YIPAVCEnginePrimitiveHandle@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00440180, __fastcall, `ret 4`; one call, at 0x004423F3 in vector<CEnginePrimitiveHandle>::_M_fill_insert 0x00442350.
// The helper with the __false_type tag is expanded, so the body is that of 0x0043F6C0 with one stack argument.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"

template CEnginePrimitiveHandle* std::uninitialized_fill_n<CEnginePrimitiveHandle*,unsigned int,CEnginePrimitiveHandle>(CEnginePrimitiveHandle*, unsigned int, const CEnginePrimitiveHandle&);

namespace {
// Fidelity: scaffolding, not retail (never called). As in 0x0041BE50: a handle that is built and destroyed makes the unit's copies of the handle's inline functions (Clear 0x0041BE70,
// the deleting destructor 0x0041C500) the ones of Fable.exe.
void UseHandle() { CEnginePrimitiveHandle handle; }
}
