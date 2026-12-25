// Leaf: ??0CHoverable@NUISystem@@QAE@J@Z
#include "engine/NUISystem_CClickable.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CHoverable::CHoverable(long def)
    : CChangingStateComponent(def)
    , StateBeforeHovered(0)
    , WasHovered(false)
    , PActionsOnHovered(0)
    , PActionsOnUnhovered(0)
{
    CManager::GetInstance()->AddObserver(this);
}
}
