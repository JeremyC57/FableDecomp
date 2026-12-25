// Leaf: ??0CSwappingStateComponent@NUISystem@@QAE@J@Z
#define FABLE_RETAIL_CSWAPPINGSTATECOMPONENT_MEMBERS
#define FABLE_RETAIL_CSWAPPINGSTATECOMPONENT_OVERRIDES
#include "engine/NUISystem_CSwappingStateComponent.h"
namespace NUISystem {
CSwappingStateComponent::~CSwappingStateComponent()
{
}

CSwappingStateComponent::CSwappingStateComponent(long def)
    : CChangingStateComponent(def)
{
    GetDataFromDef();
}
}
