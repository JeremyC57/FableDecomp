// CResourceBank::AddToLoadingQueue(CResource& resource) -- hand a resource to the bank's loading queue (CResourceList::AddResource inlined on the list at +0x40)
// Name: Ego_r.pdb ?AddToLoadingQueue@CResourceBank@@QAEXAAVCResource@@@Z (0x00B6C340, right after AddResource 0x00B6C2B0 as retail
//   0x009FC3D0 follows 0x009FC380); respelled 2026-11-16 from the descriptive AddResourceToLoadingQueue(CResource*), same bytes.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FC3D0, length 52 bytes (+12 int3 padding).
// Manifest label "CResourceBank::AddResource" is shared with the twin 0x009FC380 (the resource list at +4); this body
// works on LoadingQueue (+0x40), so it is named from use.
// Retail bytes:  lea eax,[ecx+40h] ; mov ecx,[esp+4] ; mov [ecx+8],eax ; mov edx,[eax+2Ch] ; mov [ecx+18h],edx ; mov edx,[eax+10h] ;
//                mov [ecx+0Ch],edx ; lea edx,[eax+4] ; mov [ecx+10h],edx ; mov edx,[ecx+0Ch] ; mov [edx+10h],ecx ; mov edx,[ecx+10h] ;
//                mov [edx+0Ch],ecx ; inc dword ptr [eax+20h] ; mov ecx,[ecx+14h] ; add [eax+24h],ecx ; ret 4
// PDB CResourceBank (see the landed CResourceBank::FrameEnd 0x009FC430): +0x04 CResourceList ResourceList, +0x40
// CResourceList LoadingQueue. engine/CResourceList.h: +4 Head (CResource sentinel), +0x20 ResourceCount, +0x24
// AllocatedMemory, +0x2C CurrentFrame; engine/CResource.h: +8 ResourceList, +0xC PrevResource, +0x10 NextResource,
// +0x14 ResourceSize, +0x18 LastUsedFrame. The list's AddResource (out of line at 0x009FBFE0) points the resource at
// the list, stamps the current frame, links it before the head sentinel (MRU end), counts it and adds its size.
// Shape: `inc`/`add` on memory = `#pragma optimize("s", on)`, under which the list's AddResource must be __forceinline
// (else it stays out of line); the head sentinel is reached through an inline accessor at each use, so Head.PrevResource
// is read straight off the list ([list+10h]) before the head address is formed (a cached `head` local makes the lane
// form the address first and hold the link in esi); the links are written through the resource's members.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/009fc3d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
