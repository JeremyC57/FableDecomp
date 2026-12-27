// CResourceBank::AddResource(CResource& resource) -- hand a resource to the bank's resource list (CResourceList::AddResource inlined on the list at +4)
// Leaf: ?AddResource@CResourceBank@@QAEXAAVCResource@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FC380, length 52 bytes (+12 int3 padding).
// Retail bytes:  lea eax,[ecx+4] ; mov ecx,[esp+4] ; mov [ecx+8],eax ; mov edx,[eax+2Ch] ; mov [ecx+18h],edx ; mov edx,[eax+10h] ;
//                mov [ecx+0Ch],edx ; lea edx,[eax+4] ; mov [ecx+10h],edx ; mov edx,[ecx+0Ch] ; mov [edx+10h],ecx ; mov edx,[ecx+10h] ;
//                mov [edx+0Ch],ecx ; inc dword ptr [eax+20h] ; mov ecx,[ecx+14h] ; add [eax+24h],ecx ; ret 4
// PDB CResourceBank (see the landed CResourceBank::FrameEnd 0x009FC430): +0x04 CResourceList ResourceList, +0x40
// CResourceList LoadingQueue. engine/CResourceList.h: +4 Head (CResource sentinel), +0x20 ResourceCount, +0x24
// AllocatedMemory, +0x2C CurrentFrame; engine/CResource.h: +8 ResourceList, +0xC PrevResource, +0x10 NextResource,
// +0x14 ResourceSize, +0x18 LastUsedFrame. The list's AddResource (out of line at 0x009FBFE0) points the resource at
// the list, stamps the current frame, links it before the head sentinel (MRU end), counts it and adds its size.
// Shape: `inc`/`add` on memory = `#pragma optimize("s", on)`; the list's AddResource (its own copy 0x009FBFE0) is expanded, so its body is written here on the list.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCEBANK_CURRENTFRAME_DIRECT   // the list's friend declaration of the bank
#include "engine/CResourceBank.h"
void CResourceBank::AddResource(CResource& resource)
{
    CResourceList& list = ResourceList;
    resource.ResourceList = &list;
    resource.LastUsedFrame = list.CurrentFrame;
    resource.PrevResource = list.Head.PrevResource;
    resource.NextResource = &list.Head;
    resource.PrevResource->NextResource = &resource;
    resource.NextResource->PrevResource = &resource;
    list.ResourceCount++;
    list.AllocatedMemory += resource.ResourceSize;
}
