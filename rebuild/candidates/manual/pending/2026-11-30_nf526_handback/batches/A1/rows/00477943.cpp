// CEngineLocalDetailObjectDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the implicit
//   ~CEngineLocalDetailObjectDef, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCEngineLocalDetailObjectDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00477943, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0123634C, whose RTTI type
//   descriptor is .?AVCEngineLocalDetailObjectDef@@ (rtti-vtables-full.tsv; its only slot).
// Name (NF526, 2026-11-30, HP30 header_lane screen "yes"): FableWin.pdb ??_GCEngineLocalDetailObjectDef@@UAEPAXI@Z; Ego_d carved names ??_ECEngineLocalDetailObjectDef@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CEngineLocalDetailObjectDef_ScalarDeletingDestructor@@YIPAXPAXHI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CEngineLocalDetailObjectDef.h; no header declaration needed: the destructor is implicit and virtual through the base).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CEngineLocalDetailObjectDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCEngineLocalDetailObjectDefDeletingDestructor()
{
    delete new CEngineLocalDetailObjectDef;
}
}
