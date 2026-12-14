//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009fc440 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?RemoveFromResourceList@CResource@@QAEXXZ
// Flags: /O2 /Oy /W3
// Ego_r 00B6C3C0 and FableWin 03176D40, between the list and LRU operations.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_REMOVERESOURCE
#include "fable_compiler.h"
#include "engine/CResourceList.h"

void CResource::RemoveFromResourceList()
{
    if (ResourceList)
        ResourceList->RemoveResource(*this);
}
