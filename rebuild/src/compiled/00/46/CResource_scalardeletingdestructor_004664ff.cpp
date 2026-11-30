// CResource::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCResource@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004664FF, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x012354A4, whose RTTI type
//   descriptor is .?AVCResource@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_d carved names ??_GCResource@@UAEPAXI@Z; Ego_r.pdb + FableWin.pdb ??_ECResource@@UAEPAXI@Z, the vftable slot spelling.
//   Was @CResource_vector_deleting_dtor@12 on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CResource.h under the existing opt-in(s) FABLE_RETAIL_DEF_CLASS_BASE, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CResource.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCResourceDeletingDestructor(const CResource* p)
{
    delete new CResource(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
