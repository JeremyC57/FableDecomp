// Leaf: ?AddToLoadingQueue@CResourceBank@@QAEXAAVCResource@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_TEXTUREPOOL_RESIZE_PASS30
#include "engine/CResourceBank.h"
#include "fable_compiler.h"
#pragma optimize("s", on)
FABLE_FORCEINLINE void CResourceList::AddResource(CResource& resource)
{
    resource.ResourceList = this;
    resource.LastUsedFrame = CurrentFrame;
    resource.PrevResource = Head.PrevResource;
    resource.NextResource = &Head;
    resource.PrevResource->NextResource = &resource;
    resource.NextResource->PrevResource = &resource;
    ++ResourceCount;
    AllocatedMemory += resource.ResourceSize;
}
void CResourceBank::AddToLoadingQueue(CResource& resource)
{
    LoadingQueue.AddResource(resource);
}
