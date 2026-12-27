// CResourceBank::~CResourceBank() -- destroy the loading queue and the resident-resource list (each CResourceList unhooks its embedded list-head CResource from its owning list), then the CBaseClassNonCopyable base
// Leaf: ??1CResourceBank@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009FC690, 103 bytes. Sole non-vtable callers include the ??_G 0x009FC750 (CResourceBank
//   vtable 0x0129C814 slot 0) and the owners' destructors (8 call sites + 1 tail jump).
// Callees: CResourceList::RemoveResource(CResource&) 0x009FC020 (twice, through the inlined ~CResource of each list's Head);
//   CBaseClassNonCopyable::~CBaseClassNonCopyable 0x0099A300 (tail jump).
// Identity: the first store is the CResourceBank vtable 0x0129C814 (rtti-vtables.tsv), and its slot 0 0x009FC750 is the only
//   ??_G that calls this body; Ego_r.pdb names ??1CResourceBank@@UAE@XZ (a user-declared virtual dtor: the vtable store
//   stays, a compiler-generated one would drop it).
// Layout (Ego_r.pdb, struct_layouts_egor.tsv): CResourceBank 0x7C = CBaseClassNonCopyable (vptr) + CResourceList
//   ResourceList +0x04 + CResourceList LoadingQueue +0x40; CResourceList 0x3C = CFailedAllocationHandler (vptr) + CResource
//   Head +0x04 + counters; CResource 0x1C (engine/CResource.h retail opt-in) = CIVCountedPointeeBase + ResourceList +0x08 ...
// Shape: members destroyed in reverse order (LoadingQueue +0x40 first). Retail's resource TU defines ~CResource (0x009FC550)
//   and ~CResourceList (0x009FC5C0) out of line ABOVE this body; VC7.1 expands both here on its own (same-file plain
//   members), each ending in the CIVCountedPointeeBase / CFailedAllocationHandler vtable stores of their inline base dtors.
// Classes: engine/CResourceBank.h, engine/CResourceList.h and engine/CFailedAllocationHandler.h (class table 0x0129B874: slot 0 ??_G
//   0x009D5140, slot 1 pure HandleFailedAllocation).
// The resource TU's out-of-line members above the bank destructor (retail order).
// TU: Fable.exe has the three classes CResource, CResourceList and CResourceBank in one unit (0x009FBEC0..0x009FC750). This file holds the destructors and the three constructors of it, which expand each other;
//   the rows 0x009FBEC0, 0x009FC550, 0x009FC570, 0x009FC5C0, 0x009FC5F0, 0x009FC700 and 0x009FC750 only include it (Option S).
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CRESOURCELIST_CTOR
#define FABLE_RETAIL_CRESOURCELIST_REMOVERESOURCE
#define FABLE_RETAIL_CFAILEDALLOCATIONHANDLER_DTOR_INLINE
#include "engine/CResourceBank.h"

#pragma optimize("s", on)
namespace {
// The class table of CResource and its deleting destructor 0x004664FF come from a unit that is built for size.
void* CopyResource(const CResource& resource)   // Fidelity: scaffolding, not retail; makes the compiler write the class table and the functions in it
{
    return new CResource(resource);
}
}
#pragma optimize("", on)

// Fable.exe expands it here; out of line it is 0x009FBEC0.
CResource::CResource()                                    // 0x009FBEC0
    : ResourceList(0), PrevResource(0), NextResource(0), ResourceSize(0), LastUsedFrame(0)
{
}

CResource::~CResource()                                   // 0x009FC550
{
    if (ResourceList)
        ResourceList->RemoveResource(*this);
}

CResourceList::CResourceList()                            // 0x009FC570
{
    Head.PrevResource = &Head;
    Head.NextResource = &Head;
    ResourceCount = 0;
    CurrentFrame = 0;
    DebugStatsFrame = 0;
    AllocatedMemory = 0;
    MaximumMemory = 0x7fffffff;
    UnloadDelay = 1;
    UnloadedThisFrame = 0;
}

CResourceList::~CResourceList()                           // 0x009FC5C0
{
}

CResourceBank::CResourceBank()                            // 0x009FC5F0
{
}

CResourceBank::~CResourceBank()
{
}
