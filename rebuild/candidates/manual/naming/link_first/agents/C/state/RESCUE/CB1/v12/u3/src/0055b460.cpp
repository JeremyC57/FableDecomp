// Leaf: ??0CClickable@NUISystem@@QAE@J@Z
#include "engine/NUISystem_CClickable.h"
namespace NUISystem {
CClickable::CClickable(long def)
    : CHoverable(def)
    , StateBeforeLeftClicked(0)
    , WasLeftClicked(false)
    , PActionsOnLeftClicked(0)
    , PActionsOnLeftHeld(0)
    , PActionsOnLeftUnclicked(0)
    , StateBeforeRightClicked(0)
    , WasRightClicked(false)
    , PActionsOnRightClicked(0)
{
    GetDataFromDef();
}
}
