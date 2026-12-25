// Leaf: ??0CRedefinerList@NUISystem@@QAE@J@Z
#define FABLE_RETAIL_CREDEFINERLIST_OVERRIDES
#define FABLE_RETAIL_CREDEFINERLIST_PREDEFINERLIST
#include "engine/NUISystem_CRedefinerList.h"
namespace NUISystem {
// the deleting destructor 0x00557360 expands it
inline CRedefinerList::~CRedefinerList()
{
    if (PRedefinerList == this)
        PRedefinerList = 0;
}

CRedefinerList::CRedefinerList(long def)
    : CScrollableList(def)
    , IsActivated(false)
    , RefreshAfterFade(false)
    , FadeOutTime(0.0f)
    , HaveUndefinedControls(false)
    , PUndefinedWarning(0)
    , PAcceptButton(0)
{
}
}
