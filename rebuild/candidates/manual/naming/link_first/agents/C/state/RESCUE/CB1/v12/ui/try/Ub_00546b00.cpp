// Leaf: ??0CZoomingComponent@NUISystem@@QAE@J@Z
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CZOOMINGCOMPONENT_MEMBERS
#define FABLE_RETAIL_CZOOMINGCOMPONENT_OVERRIDES
#include "engine/NUISystem_CZoomingComponent.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CZoomingComponent::~CZoomingComponent()
{
    CManager::GetInstance()->RemoveObserver(this);
}

CZoomingComponent::CZoomingComponent(long def)
    : CChangingStateComponent(def)
    , InputDelay(0.0f)
    , ScrollingSpeed(0.0f)
{
    GetDataFromDef();
}
}
