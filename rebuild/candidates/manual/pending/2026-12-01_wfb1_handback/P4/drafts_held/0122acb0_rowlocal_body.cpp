// `dynamic atexit destructor for 'LOCAL_HEAP_CDecal'` -- the inline ~CDynamicObjectHeap<116,529> on the static heap 0x01427E20: its vftable 0x0129F650,
//   Release() 0x00AF8BC0, then ~CDynamicObjectHeapBase 0x00F36C90 as the tail jump
// Leaf: ?ClearCachedDefs@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122ACB0, 30 bytes, registered with atexit by the heap's dynamic initializer.
// Identity: Ego_r.pdb / FableWin.pdb `dynamic atexit destructor for 'LOCAL_HEAP_CDecal'`; the catalog's "CTCInventoryItem::ClearCachedDefs" label
//   and the self are the landed stand-in (a compiler-generated static thunk in retail: T3).
// wfb1 (2026-12-01): was a stand-in struct storing the vftable address as a number; now the engine header's class and its destructor,
//   expanded on the global as retail's thunk does.
#include "engine/CDynamicObjectHeap.h"

template<long ObjectSize, long BlockCount>
CDynamicObjectHeap<ObjectSize, BlockCount>::~CDynamicObjectHeap()
{
    Release();
}

extern CDynamicObjectHeap<116, 529> DecalHeap;                         // 0x01427E20

void __fastcall ClearCachedDefs()
{
    DecalHeap.~CDynamicObjectHeap<116, 529>();
}
