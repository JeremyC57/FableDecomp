// NUISystem::CList::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCList@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CFA6, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x012462E4, whose RTTI type
//   descriptor is .?AVCList@NUISystem@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_r.pdb + FableWin.pdb ??_GCList@NUISystem@@UAEPAXI@Z; Ego_d carved names ??_ECList@NUISystem@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CList_ScalarDeletingDestructor@@YIPAXPAXHI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/NUISystem_CList.h; no header edit).
#include "engine/NUISystem_CList.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCListDeletingDestructor(const NUISystem::CList* p)
{
    delete new NUISystem::CList(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
