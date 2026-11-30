// CLensFlareElementDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the implicit
//   ~CLensFlareElementDef, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCLensFlareElementDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046F760, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x01236174, whose RTTI type
//   descriptor is .?AVCLensFlareElementDef@@ (rtti-vtables-full.tsv; its only slot).
// Name (NF526, 2026-11-30, HP30 header_lane screen "yes"): Ego_d carved names ??_GCLensFlareElementDef@@UAEPAXI@Z; FableWin.pdb ??_ECLensFlareElementDef@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CLensFlareElementDef_vector_deleting_dtor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CLensFlareElementDef.h; no header declaration needed: the destructor is implicit and virtual through the base).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CLensFlareElementDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCLensFlareElementDefDeletingDestructor()
{
    delete new CLensFlareElementDef;
}
}
