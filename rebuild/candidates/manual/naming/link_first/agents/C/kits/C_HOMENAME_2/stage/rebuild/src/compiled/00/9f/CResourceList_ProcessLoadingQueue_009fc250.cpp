// CResourceList::ProcessLoadingQueue(use_time_limit, end_time) -- takes the resources that have finished loading, or whose loading may be given up, out of the list, until the time is over
// Leaf: ?ProcessLoadingQueue@CResourceList@@QAEX_NN@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009FC250, 260 bytes, `ret 0Ch`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Unit: CResource::ListRemove 0x009FBFB0, RemoveResource 0x009FC020 and this function stand in one file; RemoveResource expands ListRemove, this function expands both. The rows of the other two include this file.
// Callees: GFGetTime 0x009E1BC0, CResource slots 4 to 7.
// Data: CResourceBank::ResourceAbortingEnabled 0x01396C5C.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCE_CRESOURCELIST_FRIEND
#define FABLE_RETAIL_CRESOURCELIST_REMOVERESOURCE
#define FABLE_RETAIL_CRESOURCELIST_PROCESSLOADINGQUEUE
#define FABLE_RETAIL_CRESOURCEBANK_ABORTING
#include "engine/CResourceBank.h"
#include "engine/GFGetTime.h"

void CResource::ListRemove()                              // 0x009FBFB0
{
    if (NextResource) {
        if (PrevResource->NextResource == this && NextResource->PrevResource == this) {
            PrevResource->NextResource = NextResource;
            NextResource->PrevResource = PrevResource;
        }
        PrevResource = 0;
        NextResource = 0;
    }
}

void CResourceList::RemoveResource(CResource& resource)    // 0x009FC020
{
    resource.ResourceList = 0;
    resource.ListRemove();
    --ResourceCount;
    AllocatedMemory -= resource.ResourceSize;
}

void CResourceList::ProcessLoadingQueue(bool use_time_limit, double end_time)
{
    CResource* resource = Head.NextResource;
    while (resource != &Head) {
        if (!resource)
            break;
        if (use_time_limit && GFGetTime() > end_time)
            break;
        CResource* next = resource->NextResource;
        if (CResourceBank::IsResourceAbortingEnabled() && resource->CanAbortResourceLoad(GetCurrentFrame() - resource->LastUsedFrame)) {
            RemoveResource(*resource);
            resource->OnResourceLoadAborted();
            resource = Head.NextResource;
        }
        else if (resource->IsResourceLoaded()) {
            RemoveResource(*resource);
            resource->OnResourceLoaded();
            resource = Head.NextResource;
        }
        else
            resource = next;
    }
}
