// CBrainDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCBrainDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00459AA2, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0123520C, whose RTTI type
//   descriptor is .?AVCBrainDef@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_d carved names ??_GCBrainDef@@UAEPAXI@Z; FableWin.pdb ??_ECBrainDef@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CBrainDef_vector_deleting_dtor@@YIPAXPAVCBrainDef@@HI@Z on the shared header; now the member VC7.1 emits for the shared
//   header class (engine/CBrainDef.h under the existing opt-in(s) FABLE_RETAIL_CBRAINDEF_DTOR_DECL_ONLY, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_CBRAINDEF_DTOR_DECL_ONLY
#include "engine/CBrainDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCBrainDefDeletingDestructor(const CBrainDef* p)
{
    delete new CBrainDef(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
