// NParticleEngine::CParticleSystem::ClearParticle(list<CParticle*>::iterator& it) -- release every engine primitive of the particle *it:
// Leaf: ?ClearParticle@CParticleSystem@NParticleEngine@@QAEXAAU?$_List_iterator@PAVCParticle@NParticleEngine@@U?$_Nonconst_traits@PAVCParticle@NParticleEngine@@@std@@@std@@@Z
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
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEARPARTICLE_BODY
#include "engine/CIEngine.h"
#include "engine/CParticle.h"
#include "engine/CParticleSystem.h"
#include "engine/CParticle.h"

namespace std {
// STLport __copy for the handle vector: out of line in retail (0x00440260, landed), declaration only.
template<> CEnginePrimitiveHandle* __fastcall __copy<CEnginePrimitiveHandle*, CEnginePrimitiveHandle*, int>(CEnginePrimitiveHandle*, CEnginePrimitiveHandle*, CEnginePrimitiveHandle*, const random_access_iterator_tag&, int*);
}
namespace NParticleEngine {
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared header's CParticleSystem::ClearParticle so this object emits it out of
// line as a pick-any COMDAT (retail 0x00AF5090 is that out-of-line copy). Internal to this TU; never called.
void (CParticleSystem::* ReferenceClearParticle())(CParticleSystem::ParticleIterator&)
{
    return &CParticleSystem::ClearParticle;
}
}
}
