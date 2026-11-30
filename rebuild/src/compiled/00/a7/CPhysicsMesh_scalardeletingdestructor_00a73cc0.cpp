// CPhysicsMesh::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCPhysicsMesh@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A73CC0, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0129DC68, whose RTTI type
//   descriptor is .?AVCPhysicsMesh@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_r.pdb ??_GCPhysicsMesh@@UAEPAXI@Z; FableWin.pdb ??_ECPhysicsMesh@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CPhysicsMesh_scalar_deleting_destructor@@YIPAXPAVCPhysicsMesh@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CPhysicsMesh.h under the existing opt-in(s) FABLE_RETAIL_DEF_CLASS_BASE+FABLE_RETAIL_C3DBOUNDINGSPHERE_CENTER_VALUE, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_CENTER_VALUE
#include "engine/CPhysicsMesh.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCPhysicsMeshDeletingDestructor(const CPhysicsMesh* p)
{
    delete new CPhysicsMesh(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
