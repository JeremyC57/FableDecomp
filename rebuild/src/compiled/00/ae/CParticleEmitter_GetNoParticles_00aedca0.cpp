// CParticleEmitter::GetNoParticles() const -- sums CParticleSystem::GetNoActiveParticles() over every enabled particle system
// Leaf: ?GetNoParticles@CParticleEmitter@NParticleEngine@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEDCA0, 48 bytes (`ret`). RELOCATION_MATCH.
// Name: Ego_r.pdb 0x00AB3940 + FableWin.pdb 0x02F0DF00 ?GetNoParticles@CParticleEmitter@NParticleEngine@@QBEJXZ (the spelling the landed
//   callers CParticleEmitter::StartFrame 0x00AEEBA0 and CParticleEmitterManager::DumpInfo 0x00AEAC90 bind). Callee 0x00AF3F30.
// Port (account B link-first, B_PEMITTER_1, after B_PSYSNOACTIVE_2): the row-local CParticleEmitter / CCountedPointer / vector models are
//   replaced by engine/CParticleEmitter.h (Ego_r layout, ParticleSystems vector<CCountedPointer<CParticleSystem> > +0x08; opt-ins as
//   StartFrame 0x00AEEBA0) + engine/CParticleSystem.h (IsEnabled, GetNoActiveParticles under FABLE_RETAIL_CPARTICLESYSTEM_GETNOACTIVE).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CPARTICLE_SPRITE
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_CRIGHTHANDEDSET_INTERPOLATE
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_GETINTERPOLATED
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_PASS22_GETINTERPOLATED
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_PLAIN_INLINE_PASS23
#define FABLE_RETAIL_CMATRIX3X4_PARTICLE_ADD_SET
#define FABLE_RETAIL_CMATRIX3X4_INVERSE_NO_TRANSLATE_PASS23
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_GETNOACTIVE
#include "engine/CParticleEmitter.h"
#include "engine/CParticleSystem.h"
namespace NParticleEngine {
long CParticleEmitter::GetNoParticles() const
{
    long total = 0;
    for (std::vector<CCountedPointer<CParticleSystem> >::const_iterator it = ParticleSystems.begin(); it != ParticleSystems.end(); ++it) {
        if ((*it)->IsEnabled())
            total += (*it)->GetNoActiveParticles();
    }
    return total;
}
}
