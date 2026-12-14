// Leaf: ?AddToLoadingQueue@CResourceBank@@QAEXAAVCResource@@@Z
// Flags: /O2 /Oy /W3 /Os
// CResourceBank::AddToLoadingQueue. Insert into the loading list, recording size and last-used frame.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_TEXTUREPOOL_RESIZE_PASS30
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCEBANK_CURRENTFRAME_DIRECT
#include "engine/CResourceBank.h"

void CResourceBank::AddToLoadingQueue(CResource& resource)
{
    CResourceList& queue = LoadingQueue;
    resource.ResourceList = &queue;
    resource.LastUsedFrame = queue.CurrentFrame;
    resource.PrevResource = queue.Head.PrevResource;
    resource.NextResource = &queue.Head;
    resource.PrevResource->NextResource = &resource;
    resource.NextResource->PrevResource = &resource;
    ++queue.ResourceCount;
    queue.AllocatedMemory += resource.ResourceSize;
}
