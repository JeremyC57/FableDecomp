// NHitLocations::CPhysicalPrimitiveBase::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor
// Leaf: ??_GCPhysicalPrimitiveBase@NHitLocations@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067F570, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x0125B97C, RTTI .?AVCPhysicalPrimitiveBase@NHitLocations@@, the only RTTI class table that points here; the spelling is in FableWin.pdb (Ego_d.pdb has the ??_E alias).
//   RTTI bases: none.
// Shape: the class's own empty inline destructor leaves its vftable store; then the flag test and operator delete 0x00BFE9BC.
// Naming (2026-12-22, kit B_DELDTOR_1): the self was ??_GCPhysicalPrimitiveBase@@UAEPAXI@Z: the class without its namespace, a name four rows shared.
// Model: the shared header class with its inline-destructor opt-in, the unit of the landed 0x0067F560. The helper is never called.
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#include "engine/NHitLocations_CPhysicalPrimitiveBase.h"

namespace {
// Emission harness (not a retail function): the qualified call makes VC7.1 emit the destructor, the vftable and this row's leaf. The class is abstract.
void DestroyCPhysicalPrimitiveBase(NHitLocations::CPhysicalPrimitiveBase* p)
{
    p->NHitLocations::CPhysicalPrimitiveBase::~CPhysicalPrimitiveBase();
}
}
