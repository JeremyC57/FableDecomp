// C3DClothPrimitive::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GC3DClothPrimitive@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A96000, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0129DF74, whose RTTI type
//   descriptor is .?AVC3DClothPrimitive@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_r.pdb ??_GC3DClothPrimitive@@UAEPAXI@Z; FableWin.pdb ??_EC3DClothPrimitive@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?ScalarDeletingDestructor@C3DClothPrimitive@@QAEPAXI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/C3DClothPrimitive.h under the existing opt-in(s) FABLE_RETAIL_C3DCLOTHPRIMITIVE_VIRTUAL_DTOR, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_C3DCLOTHPRIMITIVE_VIRTUAL_DTOR
#include "engine/C3DClothPrimitive.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitC3DClothPrimitiveDeletingDestructor(const C3DClothPrimitive* p)
{
    delete new C3DClothPrimitive(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
