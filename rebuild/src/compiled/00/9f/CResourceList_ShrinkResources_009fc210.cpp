// CResourceList::ShrinkResources(unsigned long) -- while AllocatedMemory + size exceeds MaximumMemory, unload the next resource (UnloadNextResource(0) @ 0x009FC170), giving up after ResourceCount tries or when nothing more unloads
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FC210, 64 bytes, thiscall, `ret 4`.
// Name: Ego_d.pdb ?ShrinkResources@CResourceList@@QAEXK@Z (the only void(unsigned long) CResourceList member besides
//   IncrementFrameCounter); its caller CResourceList::MakeFreeSpace @ 0x009FC4F0 (landed, where it is "EvictForSpace") is
//   ?MakeFreeSpace@CResourceList@@QAE_NK@Z. The callee 0x009FC170 is ?UnloadNextResource@CResourceList@@QAE_NK@Z.
//   The chunk label "CResourceList_MakeFreeSpace" names the caller.
// Layout: engine/CResourceList.h (Ego_r.pdb): ResourceCount +0x20, AllocatedMemory +0x24, MaximumMemory +0x28.
// Shape: the unsigned compare (long + unsigned long) tested before the loop and again at its foot; `count++ >= ResourceCount`
//   keeps the old count in ecx (`mov ecx,edi ; inc edi`).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009fc210 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ShrinkResources@CResourceList@@QAEXK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_UNLOAD_NEXT_PASS33
#include "engine/CResourceList.h"

void CResourceList::ShrinkResources(unsigned long size)
{
    unsigned long count = 0;
    while (AllocatedMemory + size > static_cast<unsigned long>(MaximumMemory)) {
        if (count++ >= ResourceCount)
            break;
        if (!UnloadNextResource(0))
            break;
    }
}
