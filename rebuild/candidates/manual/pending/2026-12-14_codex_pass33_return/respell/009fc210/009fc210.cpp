// Leaf: ?ShrinkResources@CResourceList@@QAEXK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_UNLOAD_NEXT_PASS33
#include "engine/CResourceList.h"

void CResourceList::ShrinkResources(unsigned long size)
{
    unsigned long count = 0;
    while (AllocatedMemory + size > static_cast<unsigned long>(MaximumMemory)) {
        if (count++ >= ResourceCount)
            break;
        if (!UnloadNextResource(0))
            break;
    }
}
