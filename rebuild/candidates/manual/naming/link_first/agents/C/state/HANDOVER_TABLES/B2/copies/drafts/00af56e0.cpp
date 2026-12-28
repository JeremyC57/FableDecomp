// NParticleEngine::CParticleSystem::DeleteAllParticles() -- for every particle: clear it, delete it and erase its list node (counting down); then clear the list and zero the count
// Leaf: ?DeleteAllParticles@CParticleSystem@NParticleEngine@@QAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF56E0, 138 bytes (padded to 144). Ego_r.pdb / FableWin.pdb
//   ?DeleteAllParticles@CParticleSystem@NParticleEngine@@QAEXXZ.
// Callees: CParticleSystem::ClearParticle(iterator&) @ 0x00AF5090 (the landed DeleteParticle 0x00AF5330 spelling), the
//   particle's virtual scalar deleting destructor (slot 0, `push 1`), free @ 0x00BFEA14 (each list node).
// Layout: as the landed same-TU sibling DeleteParticle 0x00AF5330: Particles (STLport list<CParticle*>, one header word) +0x1c,
//   NoActiveParticles +0x48.
// Shape: one loop iterator handed to ClearParticle by reference. ClearParticle (0x00AF5090) sits in this TU right above the
//   row; VC7.1 sees that its body only reads the iterator, so `it` stays in edi across the call (its frame home is refreshed
//   from edi after `it = erase(it)`: `mov edi,ebx ; mov [esp+0Ch],edi`). ClearParticle's own body
//   (row 0x00AF5090) is therefore visible through the shared header. Without it VC7.1 treats the iterator as escaped and the
//   loop needs a second frame iterator, which stores the erase result from ebx.
// Inline-budget: FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR, _ASSIGN_FORCEINLINE and FABLE_RETAIL_CPARTICLE_PARENT_INLINE_PASS33 (FABLE_FORCEINLINE) -- ??_G 0x0041C500 and __copy 0x00440260 expand the handle's Clear / assignment, ClearParticle 0x00AF5090 expands both GetParentHandle reads (without: 526 or 582 bytes for 657). FABLE_RETAIL_CPARTICLESYSTEM_CLEARPARTICLE_BODY (noinline) -- called at 0x00AF56FA.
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

#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CPARTICLE_CLEARPARENTHANDLE_ERASE
#define FABLE_RETAIL_CPARTICLE_PARENT_INLINE_PASS33
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CPARTICLE_CLEARPARTICLE
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEARPARTICLE_BODY     // 0x00AF5090
#define FABLE_RETAIL_CPARTICLESYSTEM_DELETEALLPARTICLES
#include "engine/CIEngine.h"
#include "engine/CParticle.h"
#include "engine/CParticleSystem.h"
void NParticleEngine::CParticleSystem::DeleteAllParticles()
{
    ParticleIterator it = Particles.begin();
    while (it != Particles.end()) {
        ClearParticle(it);
        delete *it;
        it = Particles.erase(it);
        --NoActiveParticles;
    }
    Particles.clear();
    NoActiveParticles = 0;
}
