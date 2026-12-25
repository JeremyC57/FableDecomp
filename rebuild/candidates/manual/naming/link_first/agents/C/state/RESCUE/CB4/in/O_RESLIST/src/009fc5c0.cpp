// CResourceList::~CResourceList() -- unhook the embedded list-head resource from its owning list, then unwind the CResource / CIVCountedPointeeBase / CFailedAllocationHandler vtables
// Leaf: ??1CResourceList@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FC5C0, 47 bytes (+ int3 padding).
// Callee: CResourceList::RemoveResource(CResource*) @ 0x009FC020 (landed; manifest "CResourceBank").
// Vtables: CResourceList 0x0129C808, CResource 0x012354A4, CIVCountedPointeeBase 0x012354D0,
// CFailedAllocationHandler 0x0129B874 (rtti-vtables.tsv).  Callers: 0x009B0458, 0x00A6A4AF,
// 0x00A6BE36, 0x00A6BFE5.
// Layout (Ego_r.pdb, engine/CResourceList.h + engine/CResource.h): CResourceList (60 bytes) = vptr
// +0, CResource Head +0x04 (vptr, IVRefCount, ResourceList +8, PrevResource +0xc, NextResource
// +0x10, ResourceSize, LastUsedFrame), ResourceCount +0x20 ... UnloadedThisFrame +0x38.
// Shape: user destructors at every level: CResourceList's vtable store, then the Head member's
// ~CResource (vtable store; `if (ResourceList) ResourceList->RemoveResource(this)`), its base
// ~CIVCountedPointeeBase (vtable store), and finally the base ~CFailedAllocationHandler (store).
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST_REMOVERESOURCE
#define FABLE_RETAIL_CFAILEDALLOCATIONHANDLER_DTOR_INLINE
#include "engine/CResourceList.h"

#pragma optimize("s", on)
namespace {
// Scaffolding, not retail: the class table of CResource and its deleting destructor 0x004664FF come from a unit that is built for size.
void* CopyResource(const CResource& resource)
{
    return new CResource(resource);
}
}
#pragma optimize("", on)

// Fable.exe expands it here; out of line it is 0x009FC550.
inline CResource::~CResource()
{
    if (ResourceList)
        ResourceList->RemoveResource(*this);
}

CResourceList::~CResourceList()
{
}
