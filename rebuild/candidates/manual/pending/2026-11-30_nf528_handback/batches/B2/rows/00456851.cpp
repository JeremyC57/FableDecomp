// CCameraManagerSetDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the implicit
//   ~CCameraManagerSetDef, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCameraManagerSetDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456851, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x01233C4C, whose RTTI type
//   descriptor is .?AVCCameraManagerSetDef@@ (rtti-vtables-full.tsv; its only slot).
// Name (NF528, 2026-11-30, HP30 header_lane screen "opt-in"): FableWin.pdb ??_GCCameraManagerSetDef@@UAEPAXI@Z; Ego_d carved names ??_ECCameraManagerSetDef@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CCameraManagerSetDef_scalar_deleting_destructor@@YIPAXPAXHI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CCameraManagerSetDef.h under the existing opt-in(s) FABLE_RETAIL_DEF_CLASS_BASE, defined row-side (R522-1; HP30 header_lane screen "opt-in")).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CCameraManagerSetDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCCameraManagerSetDefDeletingDestructor(const CCameraManagerSetDef* p)
{
    delete new CCameraManagerSetDef(*p);   // implicit copy constructor (ruling NF526-1 form): the default ctor ??0 is a landed strong row
}
}
