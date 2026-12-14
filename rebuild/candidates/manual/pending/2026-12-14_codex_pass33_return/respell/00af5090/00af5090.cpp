// Leaf: ?ClearParticle@CParticleSystem@NParticleEngine@@QAEXAAU?$_List_iterator@PAVCParticle@NParticleEngine@@U?$_Nonconst_traits@PAVCParticle@NParticleEngine@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
// STLport iterator by mutable reference, matching the shared particle system.
// Inline-budget: 00440260 expands the handle assignment. ClearParticle expands GetParentHandle.
#define FABLE_RETAIL_CPARTICLE_PARENT_INLINE_PASS33
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_LONG_CLEAR_OWNER_PASS32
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
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CPARTICLE_CLEARPARTICLE
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#include "engine/CParticleSystem.h"
#include "engine/CParticle.h"
#include "engine/CIEngine.h"
namespace NParticleEngine {
void CParticleSystem::ClearParticle(std::list<CParticle*>::iterator& it)
{
    CParticle* particle = *it;
    CEnginePrimitiveHandle handle;
    for (long group = 0; particle->GetParentHandle(group, handle); ++group) {
        if (PEngine && !handle.IsNull()) {
            long id;
            for (long index = 0; particle->GetPrimID(group, index, id); ++index)
                PEngine->ClearChildPrimitive(handle, id);
            particle->ClearParentHandle(group);
        }
    }
    particle->ClearAll();
}
}