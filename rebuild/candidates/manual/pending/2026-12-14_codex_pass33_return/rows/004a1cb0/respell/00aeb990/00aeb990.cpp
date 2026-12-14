// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_LIST_POPBACK
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CPARTICLEEMITTER_GETPRIORITY
#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_NO_NULL_STORE
// Leaf: ?PreparePrimitives@CParticleEmitterManager@NParticleEngine@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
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
void CParticleEmitterManager::PreparePrimitives(const CEnginePrimitivePrepareInfo& info)
{
    typedef std::list<CCountedPointer<CParticleEmitter> > EmitterList;
    if (IsRenderingEnabled()) {
        Cleared = false;
        float currentTime = info.Interpolate.Current.WFInterpolate;
        float bulletTime = info.Interpolate.BulletTimeCurrent.WFInterpolate;
        StartFrame(info);
        EmitterList visible;
        ActiveEmitters.FindVisible(visible,MaxVisibleEmitters,info);
        VisibleEmitterCount = visible.size();
        for (EmitterList::iterator it = visible.begin(); it != visible.end(); ++it) {
            if ((*it)->GetAlwaysUpdate())
                (*it)->PreparePrimitives(currentTime,info);
            else
                (*it)->PreparePrimitives(bulletTime,info);
        }
    } else if (!Cleared) {
        for (EmitterList::iterator it = ActiveEmitters.Begin(); it != ActiveEmitters.End(); ++it)
            (*it)->ClearAllPrimitives(info.Engine);
        Cleared = true;
    }
}
}
