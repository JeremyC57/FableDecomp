// CEngineManager::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCEngineManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00437020, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x01231584, whose RTTI type
//   descriptor is .?AVCEngineManager@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_d carved names ??_GCEngineManager@@UAEPAXI@Z; Ego_r.pdb + FableWin.pdb ??_ECEngineManager@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?ScalarDeletingDestructor@CEngineManager@@QAEPAXI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CEngineManager.h; no header edit).
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32   // 0x004360F0 as in Fable.exe
// Inline-budget: FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32 (shared header) -- the copy of 0x004360F0 has the bytes of its home with it
#include "engine/CEngineManager.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCEngineManagerDeletingDestructor(const CEngineManager* p)
{
    delete new CEngineManager(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
