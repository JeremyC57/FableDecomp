//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009fc520 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
