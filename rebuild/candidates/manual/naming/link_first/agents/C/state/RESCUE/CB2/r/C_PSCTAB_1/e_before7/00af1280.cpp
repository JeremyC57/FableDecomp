// NParticleEngine::CParticleDataBank::GetEmitterInfo @ 0x00af1280
// mov eax,[esp+4]; mov ecx,[ecx+0x1e0]; lea eax,[eax+eax*2]; lea eax,[ecx+eax*4]; ret 4
// Return &base[index], where each CCategory is 12 bytes and base = this->m_categories.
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
