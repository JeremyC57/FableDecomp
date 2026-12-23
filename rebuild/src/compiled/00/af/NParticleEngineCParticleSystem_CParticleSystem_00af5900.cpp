// NParticleEngine::CParticleSystem::~CParticleSystem() -- delete all particles and decals, destroy the members, then the base destructor
// Retail 0x00AF5900, 96 bytes. Called only from the deleting destructor 0x00AF7CC0
// (NParticleEngine::CParticleSystem vtable 0x0129F4E8 slot 0); the manifest label
// "CTCInventoryItem::OnDie" is propagated.
// Body: the own vtable store, DeleteAllParticles 0x00AF56E0 and DestroyDecals 0x00AF5770 on `this`;
// then the members die in reverse order (Ego_r.pdb names, retail offsets -- the editor build's
// containers are wider): Name (CCharString, +0x6C, ~CCharString 0x0099EAE0), UpdateParameters (+0x24,
// out-of-line destructor 0x006E2500), Decals (+0x20) and Particles (+0x1C) (one-word retail lists,
// out-of-line destructors 0x00AF6770 / 0x00AF6710), Components (CVectorMap, +0x0C) inline: the
// `__fastcall` _Destroy_range 0x00AF6F90 (first in ecx, last in edx, the empty allocator temporary by
// const reference in the high byte of the `push ecx` frame slot) and `free` 0x00BFEA14 of the block;
// finally the base destructor 0x0099A2E0 (a call: the frame slot is popped after it).
// Leaf: ??1CParticleSystem@NParticleEngine@@UAE@XZ
// Name: both PDBs (virtual). The base is CBaseClass: its destructor is 0x0099A2E0.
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
#define FABLE_RETAIL_ORBIT_UPDATE_PARAMS_PASS30                      // the parameter descriptor inherits the base destructor
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "engine/CParticleSystem.h"
namespace std { template <> void FABLE_FASTCALL __destroy_aux(pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance>*, pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance>*, const __false_type&); }   // 0x00AF6F90, called out of line

namespace NParticleEngine {
CParticleSystem::~CParticleSystem()
{
    DeleteAllParticles();
    DeleteAllDecals();
}
}
