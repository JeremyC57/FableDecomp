// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_LIST_POPBACK
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CPARTICLEEMITTER_GETPRIORITY
#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_NO_NULL_STORE
// Leaf: ?StartFrame@CParticleEmitterManager@NParticleEngine@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_PREPAREPRIMITIVES_PASS24
#define FABLE_RETAIL_EMITTER_MANAGER_PREPARE_PASS32
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CParticleEmitter.h"
#include "engine/CParticleEmitterManager.h"
namespace NParticleEngine {
void CParticleEmitterManager::StartFrame(const CEnginePrimitivePrepareInfo& info)
{
    float interpolate = info.Interpolate.Current.WFInterpolate;
    float bulletTimeInterpolate = info.Interpolate.BulletTimeCurrent.WFInterpolate;
    CParticleEmitterList::EmitterList::iterator it = ActiveEmitters.Begin();
    while (it != ActiveEmitters.End()) {
        CParticleEmitter* emitter = (*it).Get();
        if (emitter->IsDead()) {
            it = ActiveEmitters.Erase(it);
            continue;
        }
        if (emitter->IsInitialised()) {
            if (emitter->GetAlwaysUpdate())
                emitter->StartFrame(interpolate,info);
            else
                emitter->StartFrame(bulletTimeInterpolate,info);
        }
        ++it;
    }
}
}
