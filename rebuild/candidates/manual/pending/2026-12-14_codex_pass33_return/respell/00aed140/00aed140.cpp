// Leaf: ?ClearAllParticles@CParticleEmitter@NParticleEngine@@QAEXPAVCIEngine@@@Z
// Flags: /O2 /Oy /W3
// STLport iterator by mutable reference, matching the shared particle system.
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEAR_ALL_PASS33
#define FABLE_RETAIL_CPARTICLEEMITTER_CLEAR_ALL_PASS33
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DTOR
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CPARTICLE_CLEARPARTICLE
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
class CIEngine;
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CParticleSystem.h"
#include "engine/CParticle.h"
#include "engine/CIEngine.h"

namespace NParticleEngine {
void CParticleEmitter::ClearAllParticles(CIEngine* engine)
{
    if (!ClearedParticles) {
        for (std::vector<CCountedPointer<CParticleSystem> >::iterator it=ParticleSystems.begin();
             it!=ParticleSystems.end(); ++it)
            (*it)->ClearAllParticles(PrimitiveGroupHandle);
        ClearedParticles=true;
    }
}
}
