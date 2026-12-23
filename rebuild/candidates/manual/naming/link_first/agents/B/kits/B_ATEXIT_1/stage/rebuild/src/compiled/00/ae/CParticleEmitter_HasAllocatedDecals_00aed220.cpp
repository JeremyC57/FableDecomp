// NParticleEngine::CParticleEmitter::HasAllocatedDecals() -- true when any of the emitter's particle systems has active decals
// Leaf: ?HasAllocatedDecals@CParticleEmitter@NParticleEngine@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AED220.
// Name: both PDBs; the landed caller 0x00AEAF80 uses it, and the body calls CParticleSystem::GetNoActiveDecals (0x00AF3F70).
//   Was the stand-in CParticleEmitter_HasAllocatedDecals.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_HASALLOCATED
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_GETNOACTIVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CParticleEmitter.h"
#include "engine/CParticleSystem.h"

bool NParticleEngine::CParticleEmitter::HasAllocatedDecals()
{
    for (std::vector<CCountedPointer<CParticleSystem> >::iterator it = ParticleSystems.begin(); it != ParticleSystems.end(); ++it)
        if ((*it)->GetNoActiveDecals() > 0)
            return true;
    return false;
}
