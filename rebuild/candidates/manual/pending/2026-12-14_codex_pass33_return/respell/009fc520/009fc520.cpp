// Leaf: ?SetMaximumMemory@CResourceList@@QAEXK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_SET_MAXIMUM_PASS33
#include "engine/CResourceList.h"

void CResourceList::SetMaximumMemory(unsigned long size)
{
    MaximumMemory = size;
    ShrinkResources(0);
}
