// NParticleEngine::CParticleSystem::DeleteAllParticles() -- for every particle: clear it, delete it and erase its list node (counting down); then clear the list and zero the count
// Leaf: ?DeleteAllParticles@CParticleSystem@NParticleEngine@@QAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF56E0, 138 bytes (padded to 144). Ego_r.pdb / FableWin.pdb
//   ?DeleteAllParticles@CParticleSystem@NParticleEngine@@QAEXXZ.
// Callees: CParticleSystem::ClearParticle(iterator&) @ 0x00AF5090 (the landed DeleteParticle 0x00AF5330 spelling), the
//   particle's virtual scalar deleting destructor (slot 0, `push 1`), free @ 0x00BFEA14 (each list node).
// Shape: one loop iterator handed to ClearParticle by reference; the body of ClearParticle is in sight and kept out of line, so `it` stays in edi over the call.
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
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CPARTICLE_CLEARPARTICLE
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLE_CLEARPARENTHANDLE_ERASE
#define FABLE_RETAIL_CPARTICLE_PARENT_INLINE_PASS33
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEARPARTICLE_BODY
#define FABLE_RETAIL_CPARTICLESYSTEM_DELETEALLPARTICLES
#include "engine/CParticle.h"
#include "engine/CIEngine.h"
#include "engine/CParticleSystem.h"

namespace NParticleEngine {
void CParticleSystem::DeleteAllParticles()
{
    std::list<CParticle*>::iterator it = Particles.begin();
    while (it != Particles.end()) {
        ClearParticle(it);
        delete *it;
        it = Particles.erase(it);
        --NoActiveParticles;
    }
    Particles.clear();
    NoActiveParticles = 0;
}
}
