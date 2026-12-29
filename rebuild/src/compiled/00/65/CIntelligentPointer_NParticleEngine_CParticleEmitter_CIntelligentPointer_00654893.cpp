// CIntelligentPointer<NParticleEngine::CParticleEmitter>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/65/CIntelligentPointer_CIntelligentPointer_00654893.cpp: the constructor stores vtable 0x0125A26C, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@` = CIntelligentPointer<NParticleEngine::CParticleEmitter>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00654893, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)   // size-optimised TU, as the scalar deleting destructor that the table asks for
namespace NParticleEngine { class CParticleEmitter; }
template CIntelligentPointer<NParticleEngine::CParticleEmitter>::CIntelligentPointer();
