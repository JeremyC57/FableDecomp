// CAppearanceModifierScalingDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the implicit
//   ~CAppearanceModifierScalingDef, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCAppearanceModifierScalingDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00478512, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x01236434, whose RTTI type
//   descriptor is .?AVCAppearanceModifierScalingDef@@ (rtti-vtables-full.tsv; its only slot).
// Name (NF526, 2026-11-30, HP30 header_lane screen "yes"): Ego_d carved names ??_GCAppearanceModifierScalingDef@@UAEPAXI@Z; FableWin.pdb ??_ECAppearanceModifierScalingDef@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CAppearanceModifierScalingDef_ScalarDeletingDestructor@@YIPAXPAXHI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CAppearanceModifierScalingDef.h; no header declaration needed: the destructor is implicit and virtual through the base).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CAppearanceModifierScalingDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCAppearanceModifierScalingDefDeletingDestructor()
{
    delete new CAppearanceModifierScalingDef;
}
}
