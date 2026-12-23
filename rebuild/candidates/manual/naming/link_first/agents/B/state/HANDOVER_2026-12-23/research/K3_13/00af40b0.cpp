// CParticleSystem::PreparePrimitives(float, CEnginePrimitivePrepareInfo*, CEnginePrimitiveHandle*) -- forwards PreparePrimitives to every enabled component of the component map
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, Block->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF40B0, 71 bytes (`ret 0Ch`).
// Callees: the component's virtual slot 13 (`call [eax+34h]`): (time, info, this, &this->UpdateParameters, handle).
// Shape: the handle is cached in ebp before the loop, time and info are re-read from their argument slots for
// every call. Loop: the component-map walk of EnterTimelineEnd (0x00AF4070) with the end compared from memory at
// entry (`cmp ebx,[esi+10h]`: no end local before the test).
// Leaf: ?PreparePrimitives@CParticleSystem@NParticleEngine@@QAEXMABVCEnginePrimitivePrepareInfo@@AAVCEnginePrimitiveHandle@@@Z
#define FABLE_RETAIL_PARTICLE_EMITTER_VISIBILITY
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
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_ADDTOBOUNDS
#define FABLE_RETAIL_PARTICLE_EMITTER_CURRENT_POS
#define FABLE_RETAIL_KEYFRAME_MATRIX_ROWS_PASS29
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_PREPAREPRIMITIVES_PASS24
#define FABLE_RETAIL_EMITTER_MANAGER_PREPARE_PASS32
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CParticleEmitter.h"


#include "engine/CParticleSystem.h"
#include "engine/CIEngine.h"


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

