// CAbilityTrackLevelDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the implicit
//   ~CAbilityTrackLevelDef, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCAbilityTrackLevelDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00478855, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x01236504, whose RTTI type
//   descriptor is .?AVCAbilityTrackLevelDef@@ (rtti-vtables-full.tsv; its only slot).
// Name (NF528, 2026-11-30, HP30 header_lane screen "opt-in"): FableWin.pdb ??_GCAbilityTrackLevelDef@@UAEPAXI@Z; Ego_d carved names ??_ECAbilityTrackLevelDef@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CAbilityTrackLevelDef_ScalarDeletingDestructor@@YIPAXPAXHI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CAbilityTrackLevelDef.h under the existing opt-ins FABLE_RETAIL_DEF_CLASS_BASE + FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS (the class's own opt-in that declares its overrides; abstract without it), defined row-side (R522-1; HP30 header_lane screen "opt-in")).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS
#include "engine/CAbilityTrackLevelDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCAbilityTrackLevelDefDeletingDestructor()
{
    delete new CAbilityTrackLevelDef;
}
}
