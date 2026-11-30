// CIntelligentPointer<NParticleEngine::CParticleEmitter>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit
//   ~CIntelligentPointer<NParticleEngine::CParticleEmitter> expanded (a direct call to the out-of-line ~CBaseIntelligentPointer, no vptr store), then operator delete
//   when bit 0 of the flags is set; returns this
// Leaf: ??_G?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006548A5, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0125A26C, whose RTTI type
//   descriptor is .?AV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@ (rtti-vtables-full.tsv; its only slot).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (Ego_r.pdb / FableWin.pdb ??1CBaseIntelligentPointer@@UAE@XZ),
//   operator delete 0x00BFE9BC.
// Name (HP29, 2026-11-30, SLOT_PDB_CLASSES header_lane): Ego_d carved names ??_G?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAEPAXI@Z (one PDB set: used as proven); FableWin.pdb
//   ??_E?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAEPAXI@Z, the vftable slot spelling (witness 0x0079D020). Was the free __fastcall stand-in ?CIntelligentPointer_ScalarDeletingDestructor@@YIPAXPAXHI@Z
//   on the shared header; now the member VC7.1 emits for the shared header class (no header declaration needed: the
//   template's destructor is implicit and virtual through CBaseIntelligentPointer), the 0x004A9710 / 0x0065E3A3 form.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)   // size-optimised TU (the delete argument is cleaned with `pop ecx`), as the landed row had it
namespace NParticleEngine { class CParticleEmitter; }
namespace {
// Fidelity: scaffolding, not retail: constructing one makes VC7.1 emit this instantiation's vftable and its scalar deleting destructor (the
// row's leaf). Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitIntelligentPointerDeletingDestructor()
{
    delete new CIntelligentPointer<NParticleEngine::CParticleEmitter>;
}
}
