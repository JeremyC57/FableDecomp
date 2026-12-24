// NParticleEngine::CParticleEmitterInfo::CEmitterData::CEmitterData(CParticleEmitterInfo& owner) -- base CResource(), own vtable, two null counted pointers, the owner
// Leaf: ??0CEmitterData@CParticleEmitterInfo@NParticleEngine@@QAE@AAV12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF19A0, length 41 bytes.
// Callees: CResource::CResource @ 0x009FBEC0. This class's vtable is 0x0129F354
// (rtti-vtables.tsv: NParticleEngine::CParticleEmitterInfo::CEmitterData). CResource spans
// +0..+0x1c. The vtable store precedes the four register-zeroed stores at +0x1c..+0x28 (an
// embedded member object with an inline constructor); the argument is assigned to +0x2c in the body.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY   // 0x00AF1BD0 calls both pointer destructors
#include "engine/NParticleEngine_CParticleEmitterInfo.h"

NParticleEngine::CParticleEmitterInfo::CEmitterData::CEmitterData(CParticleEmitterInfo& owner)
    : CResource()
{
    Owner = &owner;
}