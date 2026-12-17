// CDynamicObjectHeap<24,853>::CDynamicObjectHeap(bool allowHeapToGrow) -- the fixed-size object heap's constructor: base heap constructor, the grow flag stored, the free list and the start block's link cleared, then the 853 embedded 24-byte entries pushed onto the free list
// Leaf: ??0?$CDynamicObjectHeap@$0BI@$0DFF@@@QAE@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF8700, 68 bytes, __fastcall `ret 4`, returns this.
// Identity: FableWin.pdb name set `??0?$CDynamicObjectHeap@$0BI@$0DFF@@@QAE@_N@Z`; the vtable it stores, 0x0129F638, has the
//   RTTI type descriptor `.?AV?$CDynamicObjectHeap@$0BI@$0DFF@@@` (CDynamicObjectHeap<24,853>; slot 0 the deleting
//   destructor 0x00AF8A40, slot 1 0x00AF8780). No direct call sites (the global heap instances are built by the static
//   initialisers at 0x012244F5.., which inline the same body).
// Model: engine/CDynamicObjectHeap.h (P5C_HEAP_2: was a row-local copy of the class; the shared header is the PDB layout), the constructor
//   defined out of line here as retail's TU emitted it; the vftable slot 0 references ??_E as VC7.1's weak-external alias of ??_G.
// Callees: CDynamicObjectHeapBase::CDynamicObjectHeapBase() 0x00F36C60 (landed).
// Layout: Ego_r.pdb CDynamicObjectHeap<N,M>: base CDynamicObjectHeapBase (0x14: vptr, AllocCount, TotalAllocatorBlocks,
//   RefCountReleaseEnabled, HeapNext), FreeList +0x14, StartBlock +0x18 = {CObjectEntry Blocks[853] (0x18 each),
//   NextEntry +0x4ff8 -> +0x5010}, AllowHeapToGrow +0x5014. The same model as the landed CreateMoreBlocks 0x00AF88A0 and
//   the <116,529> constructor 0x00AF8B40.
// Label: catalog "CDynamicObjectHeapBase_Construct_Small" is descriptive.
// Shape: as 0x00AF8B40: the flag, FreeList and StartBlock.NextEntry assigned in the body (scheduled before the vtable store),
//   then the push-front loop as a counted `dec ecx ; jne` with FreeList re-read every iteration.
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#include "engine/CDynamicObjectHeap.h"

template <long ObjectSize, long BlockCount>
CDynamicObjectHeap<ObjectSize, BlockCount>::CDynamicObjectHeap(bool allow_heap_to_grow)
{
    AllowHeapToGrow = allow_heap_to_grow;
    FreeList = 0;
    StartBlock.NextEntry = 0;
    for (long i = 0; i < BlockCount; ++i) {
        CObjectEntry* entry = &StartBlock.Blocks[i];
        entry->NextEntry = FreeList;
        FreeList = entry;
    }
}

template CDynamicObjectHeap<24, 853>::CDynamicObjectHeap(bool);
