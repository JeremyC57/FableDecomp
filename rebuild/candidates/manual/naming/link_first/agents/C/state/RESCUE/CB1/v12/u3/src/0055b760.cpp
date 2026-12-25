// Leaf: ??1CClickable@NUISystem@@UAE@XZ
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NUISystem_CClickable.h"
namespace NUISystem {
CClickable::~CClickable()
{
    delete PActionsOnLeftClicked;
    delete PActionsOnRightClicked;
    delete PActionsOnLeftHeld;
    delete PActionsOnLeftUnclicked;
}
}
