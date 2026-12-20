// NParticleEngine::CParticleSystem::GetNoActiveDecals() const -- the system's own active decals count plus every enabled component's GetDecalCount()
// Leaf: ?GetNoActiveDecals@CParticleSystem@NParticleEngine@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF3F70, thiscall const, returns long.
// Identity: Ego_r.pdb + FableWin.pdb ?GetNoActiveDecals@CParticleSystem@NParticleEngine@@QBEJXZ. Its retail callers are
//   CParticleEmitter::HasAllocatedDecals (0x00AED220) and CParticleEmitter::GetNoDecals (0x00AEDCD0), the emitter's Decals accessors (PDB names, landed). Was the
//   stand-in ?CParticleSystem_GetNoActiveDecals@@YIJPAUCParticleSystem@@@Z (a __fastcall free function on a padded struct; group-1
//   collision: one spelling defined strongly at 0x00AF3F30 and 0x00AF3F70).
// Body: walks Components (the CVectorMap of pair<EPSCType, CComponentInstance>, 24-byte entries at +0x0C/+0x10), adds
//   Component->GetDecalCount() (CPSCBase vtable +0x6C) for each Enabled instance, and returns NoActiveDecals (+0x4C) plus that sum.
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
#include "engine/CComponentInstance.h"

namespace NParticleEngine {

long CParticleSystem::GetNoActiveDecals() const
{
    long count = 0;
    for (CVectorMap<EPSCType, CComponentInstance, CKeyPairCompareLess<EPSCType, CComponentInstance> >::const_iterator it = Components.begin();
         it != Components.end(); ++it) {
        const CComponentInstance& instance = it->second;
        if (instance.Enabled)
            count += instance.Component->GetDecalCount();
    }
    return NoActiveDecals + count;
}

}
