//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/009fbf50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetAsUnloadable@CResource@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE_SET_AS_UNLOADABLE_PASS33
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#include "engine/CResourceList.h"
void CResource::SetAsUnloadable() {
    if (ResourceList) LastUsedFrame=ResourceList->CurrentFrame-ResourceList->UnloadDelay;
}
