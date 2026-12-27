// NParticleEngine::CParticleDataBank::GetParticleEmitterInfo(unsigned long index) -- the record of one emitter
// Leaf: ?GetParticleEmitterInfo@CParticleDataBank@NParticleEngine@@QAEPAVCParticleEmitterInfo@2@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF1280. Returns &ParticleEmitters[index] (+0x1e0, 12 bytes each).
// Class (account C, 2026-12-27): engine/NParticleEngine_CParticleDataBank.h (was a local model).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/NParticleEngine_CParticleDataBank.h"

namespace NParticleEngine {

CParticleEmitterInfo* CParticleDataBank::GetParticleEmitterInfo(unsigned long index)
{
    return &ParticleEmitters[index];
}
}
