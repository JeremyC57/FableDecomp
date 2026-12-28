// CEngineResourceManager::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCEngineResourceManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3ECA0, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x012A1B3C, whose RTTI type
//   descriptor is .?AVCEngineResourceManager@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_d carved names ??_GCEngineResourceManager@@UAEPAXI@Z; Ego_r.pdb + FableWin.pdb ??_ECEngineResourceManager@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CEngineResourceManager_scalar_deleting_destructor@@YIPAXPAVCEngineResourceManager@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CEngineResourceManager.h under the existing opt-in(s) FABLE_RETAIL_CENGINERESOURCEMANAGER, defined row-side (R522-1); no header edit).
#ifndef FABLE_RETAIL_VT_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_VT_CENGINERESOURCEMANAGER
#endif
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#include "engine/CEngineResourceManager.h"
// The base class's destructor with the text of its row 0x00B59730: its deleting destructor 0x00B59780 (written here with the base's
// table) expands it.
inline CEngineComponent::~CEngineComponent()
{
    if (GlobalPointerAddress)
        *GlobalPointerAddress = 0;
}
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCEngineResourceManagerDeletingDestructor(const CEngineResourceManager* p)
{
    delete new CEngineResourceManager(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
