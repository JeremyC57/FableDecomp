// CResourceBank::CResourceBank() -- construct the resident-resource list and the loading queue (each a CResourceList with a circular dummy head and an unlimited memory budget)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FC5F0, length 156 bytes (+4 int3 padding).
// PDB layout: CResourceBank (0x7C) = CBaseClassNonCopyable base (vptr) + CResourceList ResourceList (+0x04) +
// CResourceList LoadingQueue (+0x40); CResourceList (0x3C, engine/CResourceList.h) = vptr, CResource Head (+0x04),
// ResourceCount, AllocatedMemory, MaximumMemory, CurrentFrame, DebugStatsFrame, UnloadDelay, UnloadedThisFrame;
// CResource (0x1C) = vptr, a count word (+0x04, starts at 1), ResourceList, PrevResource, NextResource,
// ResourceSize, LastUsedFrame.
// Vtables: CResourceBank 0x0129C814, CResourceList 0x0129C808, CResource 0x012354A4 (rtti-vtables.tsv).
// Callee: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0 (stores 0x0129A7C4).
// Shape: CResource derives from the polymorphic CIVCountedPointeeBase (PDB: vptr + IVRefCount at +4, ctor sets the count
// to 1), so the head's base ctor runs first and its dead vtable store is dropped; both lists are built by the same inline ctor; the count word of the dummy head is set by an inline
// base of CResource (it stores before CResource's vtable store in the second copy); the list ctor body links the
// head to itself and sets the counters in retail's store order (count, frames, memory, budget, delay, unloaded).
// Model: engine/CResourceBank.h and engine/CResourceList.h.
// Leaf: ??0CResourceBank@@QAE@XZ
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CRESOURCELIST_CTOR
#define FABLE_RETAIL_CFAILEDALLOCATIONHANDLER_DTOR_INLINE
#include "engine/CResourceBank.h"

#pragma optimize("s", on)
namespace {
// Scaffolding, not retail: the class table of CResource and its deleting destructor 0x004664FF come from a unit that is built for size.
void* CopyResource(const CResource& resource)
{
    return new CResource(resource);
}
}
#pragma optimize("", on)

// Fable.exe expands it here; out of line it is 0x009FBEC0.
inline CResource::CResource()
    : ResourceList(0), PrevResource(0), NextResource(0), ResourceSize(0), LastUsedFrame(0)
{
}

// Fable.exe expands it here, twice; out of line it is 0x009FC570.
inline CResourceList::CResourceList()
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

CResourceBank::CResourceBank()
{
}
