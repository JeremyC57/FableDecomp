// CEnginePrimitiveOcclusionGroupManager::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCEnginePrimitiveOcclusionGroupManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B38870, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x012A1308, whose RTTI type
//   descriptor is .?AVCEnginePrimitiveOcclusionGroupManager@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_r.pdb ??_GCEnginePrimitiveOcclusionGroupManager@@UAEPAXI@Z; FableWin.pdb ??_ECEnginePrimitiveOcclusionGroupManager@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CEnginePrimitiveOcclusionGroupManager_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveOcclusionGroupManager@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CEnginePrimitiveOcclusionGroupManager.h under the existing opt-in(s) FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONGROUPMANAGER_RTTI_DECLS+FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONGROUPMANAGER_CLASS+FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONGROUPMANAGER_RTTI_DECLS
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONGROUPMANAGER_CLASS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CEnginePrimitiveOcclusionGroupManager.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCEnginePrimitiveOcclusionGroupManagerDeletingDestructor(const CEnginePrimitiveOcclusionGroupManager* p)
{
    delete new CEnginePrimitiveOcclusionGroupManager(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
