// CSpecialAbilitiesUnholyPowerDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCSpecialAbilitiesUnholyPowerDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004582BA, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x012348E4, whose RTTI type
//   descriptor is .?AVCSpecialAbilitiesUnholyPowerDef@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): FableWin.pdb ??_GCSpecialAbilitiesUnholyPowerDef@@UAEPAXI@Z; Ego_d carved names ??_ECSpecialAbilitiesUnholyPowerDef@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CSpecialAbilitiesUnholyPowerDef_scalar_deleting_destructor@@YIPAXPAVCSpecialAbilitiesUnholyPowerDef@@HI@Z on the shared header; now the member VC7.1 emits for the shared
//   header class (engine/CSpecialAbilitiesUnholyPowerDef.h under the existing opt-in(s) FABLE_RETAIL_CSPECIALABILITIESUNHOLYPOWERDEF_DTOR_DECL_ONLY, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_CSPECIALABILITIESUNHOLYPOWERDEF_DTOR_DECL_ONLY
#include "engine/CSpecialAbilitiesUnholyPowerDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCSpecialAbilitiesUnholyPowerDefDeletingDestructor(const CSpecialAbilitiesUnholyPowerDef* p)
{
    delete new CSpecialAbilitiesUnholyPowerDef(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
