// NHitLocations::CPhysicalPrimitiveBase::~CPhysicalPrimitiveBase() -- the abstract hit-location primitive base's empty virtual destructor:
//   only the class's own vftable store remains (`mov dword ptr [ecx],125B97Ch ; ret`)
// Leaf: ??1CPhysicalPrimitiveBase@NHitLocations@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067F560, 7 bytes. No code or data reference reaches it in Fable.exe: the class's deleting
//   destructor 0x0067F570 (slot 0 of the vftable) and CPhysicalPrimitiveCylinder's 0x0067F770 expand the destructor themselves.
// Names (CX1 CX1_PPBASE_1, link-first group 1): FableWin.pdb ??1CPhysicalPrimitiveBase@NHitLocations@@UAE@XZ (one PDB);
//   the stored vftable 0x0125B97C is CPhysicalPrimitiveBase's own (RTTI .?AVCPhysicalPrimitiveBase@NHitLocations@@). Was the gap-scan stand-in
//   T::~T (`??1T@@QAE@XZ`, the shared 175-home spelling) on a local one-method class.
// Model: the shared engine/NHitLocations_CPhysicalPrimitiveBase.h with its FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR opt-in:
//   the empty destructor is inline, as retail's expansions say, so this row is a pick-any home of the COMDAT (rule 3); the landed 0x0067FDD0
//   emits the same COMDAT, comdat_cmp IDENTICAL (selection 2, bytes, relocation names). The object also emits the class's vftable and
//   deleting destructor COMDATs.
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#include "engine/NHitLocations_CPhysicalPrimitiveBase.h"

namespace {
// Emission harness (not a retail function): a qualified call makes VC7.1 emit the inline destructor's COMDAT (a destructor's
// address cannot be taken), as the DEFDTOR rows do.
void DestroyCPhysicalPrimitiveBase(NHitLocations::CPhysicalPrimitiveBase* p)
{
    p->NHitLocations::CPhysicalPrimitiveBase::~CPhysicalPrimitiveBase();
}
}
