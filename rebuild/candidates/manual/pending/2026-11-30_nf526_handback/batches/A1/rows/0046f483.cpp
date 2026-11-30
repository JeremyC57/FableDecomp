// CAbilityButtonGuiDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the implicit
//   ~CAbilityButtonGuiDef, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCAbilityButtonGuiDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046F483, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0123610C, whose RTTI type
//   descriptor is .?AVCAbilityButtonGuiDef@@ (rtti-vtables-full.tsv; its only slot).
// Name (NF526, 2026-11-30, HP30 header_lane screen "yes"): Ego_d carved names ??_GCAbilityButtonGuiDef@@UAEPAXI@Z; FableWin.pdb ??_ECAbilityButtonGuiDef@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CAbilityButtonGuiDef_vector_deleting_dtor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CAbilityButtonGuiDef.h; no header declaration needed: the destructor is implicit and virtual through the base).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CAbilityButtonGuiDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCAbilityButtonGuiDefDeletingDestructor()
{
    delete new CAbilityButtonGuiDef;
}
}
