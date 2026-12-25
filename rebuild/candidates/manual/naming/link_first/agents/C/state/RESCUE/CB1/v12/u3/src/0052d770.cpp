// Leaf: ??_GCChangingStateComponent@NUISystem@@UAEPAXI@Z
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "engine/NUISystem_CChangingStateComponent.h"
namespace NUISystem {
inline CChangingStateComponent::~CChangingStateComponent()
{
}

// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks
void DestroyOne(CChangingStateComponent* component)
{
    component->CChangingStateComponent::~CChangingStateComponent();
}
}
