// NParticleEngine::CParticleSystem::Clear() -- delete the particles and the decals of the system
// Leaf: ?Clear@CParticleSystem@NParticleEngine@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF5890, 16 bytes; the second call is a tail jump. No direct caller.
// Name: by elimination. It stands between Kill 0x00AF5870 and ClearAllParticles 0x00AF58A0 of the class; Clear() is the one member without parameters
//   and result of Ego_r.pdb and FableWin.pdb that fits this body and has no known address. It is not the only one without an address
//   (EnterTimelineEnd has none either), so this is the best guess, not a proof.
// Callees: DeleteAllParticles 0x00AF56E0, DeleteAllDecals 0x00AF5770.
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
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CDECAL
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEARDECAL
#define FABLE_RETAIL_CPARTICLESYSTEM_DECAL_OWNERS
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CPARTICLESYSTEM_DELETEALLPARTICLES
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEAR
#include "engine/CParticleSystem.h"

namespace NParticleEngine {
void CParticleSystem::Clear()
{
    DeleteAllParticles();
    DeleteAllDecals();
}
}
