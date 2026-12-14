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
