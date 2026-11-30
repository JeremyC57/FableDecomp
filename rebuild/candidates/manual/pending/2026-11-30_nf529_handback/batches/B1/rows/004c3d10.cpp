// C3DAnimationInterpolator::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GC3DAnimationInterpolator@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C3D10, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x01239840, whose RTTI type
//   descriptor is .?AVC3DAnimationInterpolator@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_d carved names ??_GC3DAnimationInterpolator@@UAEPAXI@Z; Ego_r.pdb + FableWin.pdb ??_EC3DAnimationInterpolator@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?C3DAnimationInterpolator_scalar_deleting_destructor@@YIPAXPAVC3DAnimationInterpolator@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/C3DAnimationInterpolator.h; no header edit).
#include "engine/CBaseClass.h"
#include "engine/C3DAnimationInterpolator.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitC3DAnimationInterpolatorDeletingDestructor(const C3DAnimationInterpolator* p)
{
    delete new C3DAnimationInterpolator(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
