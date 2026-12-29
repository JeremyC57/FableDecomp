// NParticleEngine::CParticleSystem::PeekEmitterEndTransform() const -- the parent emitter's EndTransform, by reference
// Leaf: ?PeekEmitterEndTransform@CParticleSystem@NParticleEngine@@ABEABVCMatrix3x4@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF3D90: mov eax,[ecx+4] (PParentEmitter); add eax,0x110; ret. The twin of PeekEmitterTransform 0x00AF3D80.
// Name: Ego_r.pdb and FableWin.pdb (private const). Layout: engine/CParticleSystem.h and engine/CParticleEmitter.h.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPARTICLESYSTEM_PEEKEMITTERTRANSFORM
#define FABLE_RETAIL_CPARTICLESYSTEM_PEEKEMITTERTRANSFORM_SIBLINGS
#include "engine/CParticleEmitter.h"
#include "engine/CParticleSystem.h"

const CMatrix3x4& NParticleEngine::CParticleSystem::PeekEmitterEndTransform() const
{
    return *(const CMatrix3x4*)PParentEmitter->EndTransform;
}
