// Leaf: ??0CDynamicList@NUISystem@@QAE@J@Z
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CDYNAMICLIST_MEMBERS
#define FABLE_RETAIL_CDYNAMICLIST_OVERRIDES
#include "engine/NUISystem_CDynamicList.h"
namespace NUISystem {
CDynamicList::CDynamicList(long def)
    : CChangingStateComponent(def)
    , BInitialised(0)
    , TopIndex(0)
    , SelectionIndex(0)
    , NumVisible(0)
{
    GetDataFromDef();
}

CDynamicList::~CDynamicList()
{
}
}
