// CBaseClass::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCBaseClass@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004371F0, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x01231710, whose RTTI type
//   descriptor is .?AVCBaseClass@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_d carved names ??_GCBaseClass@@UAEPAXI@Z; FableWin.pdb ??_ECBaseClass@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?ScalarDeletingDestructor@CBaseClass@@QAEPAXI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CBaseClass.h; no header edit).
#include "engine/CBaseClass.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCBaseClassDeletingDestructor(const CBaseClass* p)
{
    delete new CBaseClass(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
