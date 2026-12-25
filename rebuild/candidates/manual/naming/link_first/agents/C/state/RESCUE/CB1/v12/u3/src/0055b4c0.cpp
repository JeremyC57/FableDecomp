// Leaf: ??0CClickable@NUISystem@@QAE@ABV01@@Z
#include "engine/NUISystem_CClickable.h"
namespace NUISystem {
CClickable::CClickable(const CClickable& other)
    : CHoverable(other)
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
