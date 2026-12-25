// Leaf: ??0CHoverable@NUISystem@@QAE@ABV01@@Z
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#include "engine/NUISystem_CClickable.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CHoverable::CHoverable(const CHoverable& other)
    : CChangingStateComponent(other)
    , StateBeforeHovered(0)
    , WasHovered(false)
    , PActionsOnHovered(0)
    , PActionsOnUnhovered(0)
{
    CManager::GetInstance()->AddObserver(this);
}
}
