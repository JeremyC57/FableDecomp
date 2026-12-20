// CParticleEmitter::GetNoParticles() -- sums CParticleSystem::GetNoActiveParticles() over every enabled particle system
// Leaf: ?GetNoParticles@CParticleEmitter@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEDCA0, length 48 bytes (`ret`).
// Callees: CParticleSystem::GetNoActiveParticles() @ 0x00AF3F30 (returns NoActiveParticles (+0x48) plus the components' virtual counts).
// Identity: the manifest names both this body and its twin "CParticleEmitter::GetNoDecals"; the
// callee returns the PDB member NoActiveParticles, so this one is GetNoParticles. The twin is 0x00AEDCD0 GetNoDecals; the
// callers (0x00AEEBC3/0x00AEEBCE, 0x00B0C879/0x00B0C8E9) call both.
// Layout: ParticleSystems (retail 12-byte vector of 8-byte CCountedPointer<CParticleSystem>) at
// +0x08 -- engine/CParticleEmitter.h keeps it opaque and 16 bytes wide (PDB), so the emitter is
// modelled locally; CParticleSystem is the shared engine/CParticleSystem.h (bool bit-fields at +0x50, Enabled bit 1).
// Shape: the total lives in ebp (zeroed after both vector words are loaded), top-tested walk with
// `last` re-read each pass, `add ebp,eax` after each call.

// B2b (kit B_PSYSNOACTIVE_2, replaces B1's B_PSYSNOACTIVE_1): the callee is the shared header's member as the PDB spells it,
//   NParticleEngine::CParticleSystem::GetNoActiveParticles() const (?GetNoActiveParticles@CParticleSystem@NParticleEngine@@QBEJXZ, Ego_r.pdb + FableWin.pdb,
//   opt-in FABLE_RETAIL_CPARTICLESYSTEM_GETNOACTIVE); the call bound ?GetNoActiveParticles@CParticleSystem@@QAEJXZ, which no row defines
//   (unresolved). The Enabled test is the header's inline IsEnabled() (+0x50 bit 1). The leaf is unchanged.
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
#define FABLE_RETAIL_CDECAL
#define FABLE_RETAIL_CDECAL_CLEAR
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_GETNOACTIVE
#include "engine/CParticleSystem.h"

using NParticleEngine::CParticleSystem;

struct CParticleSystemPtr {                                               // CCountedPointer<CParticleSystem> (8 bytes)
    CParticleSystem* m_pObject;
    void*            m_pCount;
};

struct CParticleSystemPtrVector {                                         // retail vector<CCountedPointer<CParticleSystem> > (12 bytes)
    CParticleSystemPtr* m_first;
    CParticleSystemPtr* m_last;
    CParticleSystemPtr* m_end;
};

struct CParticleEmitter {
    virtual void v00();
    unsigned char            _base4[4];                                   // +0x04
    CParticleSystemPtrVector ParticleSystems;                             // +0x08
    long GetNoParticles();
};

long CParticleEmitter::GetNoParticles()
{
    long total = 0;
    for (CParticleSystemPtr* it = ParticleSystems.m_first; it != ParticleSystems.m_last; ++it) {
        CParticleSystem* system = it->m_pObject;
        if (system->IsEnabled())
            total += system->GetNoActiveParticles();
    }
    return total;
}