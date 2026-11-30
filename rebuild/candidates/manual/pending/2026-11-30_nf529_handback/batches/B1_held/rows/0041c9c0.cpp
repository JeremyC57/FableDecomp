// CSurface::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCSurface@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C9C0, 36 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0122F84C, whose RTTI type
//   descriptor is .?AVCSurface@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_r.pdb ??_GCSurface@@UAEPAXI@Z; FableWin.pdb ??_ECSurface@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CSurface_scalar_deleting_destructor@@YIPAXPAVCSurface@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CSurface.h under the existing opt-in(s) FABLE_RETAIL_CSURFACE+FABLE_RETAIL_CSURFACE_COPYFROMMEMORY, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#include "engine/CSurface.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCSurfaceDeletingDestructor(const CSurface* p)
{
    delete new CSurface(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
