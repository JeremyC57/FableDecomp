// Leaf: ??0CParticleEffect@NUISystem@@QAE@J@Z
#define FABLE_RETAIL_CPARTICLEEFFECT_OVERRIDES
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#include "engine/NUISystem_CParticleEffect.h"
#include "engine/CParticleEmitter.h"
namespace NUISystem {
CParticleEffect::CParticleEffect(long def)
    : CChangingStateComponent(def)
    , PHandle(0)
{
    GetDataFromDef();
}

CParticleEffect::~CParticleEffect()
{
    if (PHandle) {
        PHandle->Kill();
        PHandle = 0;
    }
}
}
