// Leaf: ?MakeFreeSpace@CResourceList@@QAE_NK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#include "engine/CResourceList.h"

bool CResourceList::MakeFreeSpace(unsigned long bytes)
{
    ShrinkResources(bytes);
    return AllocatedMemory + bytes <= static_cast<unsigned long>(MaximumMemory) ? true : false;
}
