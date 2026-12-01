// `dynamic atexit destructor for 'LOCAL_HEAP_CParticle'` -- the inline ~CDynamicObjectHeap<156,2100> on the static heap 0x013D7E50: its vftable 0x0129F644,
//   Release() 0x00AF8860, then ~CDynamicObjectHeapBase 0x00F36C90 as the tail jump
// Leaf: ?ClearCachedDefs@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122AC90, 30 bytes, registered with atexit by the heap's dynamic initializer.
// Identity: Ego_r.pdb / FableWin.pdb `dynamic atexit destructor for 'LOCAL_HEAP_CParticle'`; the catalog's "CTCInventoryItem::ClearCachedDefs" label
//   and the self are the landed stand-in (a compiler-generated static thunk in retail: T3).
// wfb1 (2026-12-01): was a stand-in struct storing the vftable address as a number; now the engine header's class and its destructor,
//   expanded on the global as retail's thunk does.
#include "engine/CDynamicObjectHeap.h"

template<long ObjectSize, long BlockCount>
CDynamicObjectHeap<ObjectSize, BlockCount>::~CDynamicObjectHeap()
{
    Release();
}

extern CDynamicObjectHeap<156, 2100> LOCAL_HEAP_CParticle;                         // 0x013D7E50

void __fastcall ClearCachedDefs()
{
    LOCAL_HEAP_CParticle.~CDynamicObjectHeap<156, 2100>();
}
