// Flags: /O2 /Oy /W3
// Leaf: ?PreparePrimitives@CParticleSystem@NParticleEngine@@QAEXMABVCEnginePrimitivePrepareInfo@@AAVCEnginePrimitiveHandle@@@Z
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
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_PARTICLE_SYSTEM_SCENE_QUERY_PASS32
#include "engine/CParticleSystem.h"
#include "engine/C3DBoundingSphere.h"

namespace NParticleEngine {
typedef CVectorMap<EPSCType, CComponentInstance, CKeyPairCompareLess<EPSCType, CComponentInstance> > ComponentMap;

void CParticleSystem::PreparePrimitives(float interpolate, const CEnginePrimitivePrepareInfo& info,
                                        CEnginePrimitiveHandle& emitter_group_prim)
{
    for (ComponentMap::const_iterator it_component = Components.begin(); it_component != Components.end(); ++it_component) {
        const CComponentInstance& comp_inst = it_component->second;
        if (comp_inst.Enabled)
            comp_inst.Component->PreparePrimitives(interpolate, info, *this, UpdateParameters, emitter_group_prim);
    }
}
}
