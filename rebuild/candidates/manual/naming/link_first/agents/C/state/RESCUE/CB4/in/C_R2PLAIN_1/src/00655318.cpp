// CIntelligentPointer<NParticleEngine::CParticleEmitter>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@QAE@PAVCParticleEmitter@NParticleEngine@@@Z
// Naming wave 35c: the exact FableWin.pdb + Ego_r.pdb symbol (the landed NPlayerGui::CStatBar::ClearGraphics 0x00645F8D binds it); body unchanged.
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/65/CIntelligentPointer_CIntelligentPointer_00655318.cpp: the constructor stores vtable 0x0125A26C, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@` = CIntelligentPointer<NParticleEngine::CParticleEmitter>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655318, 31 bytes.
// Model: the shared engine/CIntelligentPointer.h (retail branch), as the landed deleting destructor 0x006548A5 of the same instantiation.
#pragma optimize("s", on)   // size-optimised TU: push dword ptr [esp+8]
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CPARTICLEEMITTER
#include "engine/CParticleEmitter.h"
#include "engine/CIntelligentPointer.h"

template CIntelligentPointer<NParticleEngine::CParticleEmitter>::CIntelligentPointer(NParticleEngine::CParticleEmitter*);
