// Leaf: ??_GCFrontEndList@NUISystem@@UAEPAXI@Z
#define FABLE_RETAIL_CLISTSTATE_STRUCT
#include "engine/NUISystem_CFrontEndList.h"
namespace NUISystem {
// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks
void DestroyOne(CFrontEndList* component)
{
    component->CFrontEndList::~CFrontEndList();
}
}
