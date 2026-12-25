// Leaf: ??_GCRedefinerList@NUISystem@@UAEPAXI@Z
#define FABLE_RETAIL_CREDEFINERLIST_OVERRIDES
#define FABLE_RETAIL_CREDEFINERLIST_PREDEFINERLIST
#include "engine/NUISystem_CRedefinerList.h"
namespace NUISystem {
inline CRedefinerList::~CRedefinerList()
{
    if (PRedefinerList == this)
        PRedefinerList = 0;
}

// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks
void DestroyOne(CRedefinerList* component)
{
    component->CRedefinerList::~CRedefinerList();
}
}
