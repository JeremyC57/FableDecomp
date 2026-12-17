// CDynamicObjectHeap<116,529>::CDynamicObjectHeap(bool allowHeapToGrow) -- the fixed-size object heap's constructor: base heap constructor (0x00F36C60), the grow flag stored, the free list and the start block's link cleared, then the 529 embedded 116-byte entries pushed onto the free list
// Leaf: ??0?$CDynamicObjectHeap@$0HE@$0CBB@@@QAE@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF8B40, 68 bytes, __fastcall `ret 4`, returns this.
// Identity: the vtable it stores, 0x0129F650, has the RTTI type descriptor `.?AV?$CDynamicObjectHeap@$0HE@$0CBB@@@`
//   (CDynamicObjectHeap<116,529>); the same template as the landed <24,853> constructor 0x00AF8700 (FableWin.pdb
//   `??0?$CDynamicObjectHeap@$0BI@$0DFF@@@QAE@_N@Z`) and the landed <116,529> CreateMoreBlocks 0x00AF8C00.
//   Renamed from the non-template stand-in CDynamicObjectHeap_116_529 (the chunk label
//   CSpecialAbilitiesGhostSwordDef::operator= was propagated garbage).
// Model: engine/CDynamicObjectHeap.h (P5C_HEAP_2: was a row-local copy of the class; the shared header is the PDB layout), the constructor
//   defined out of line here as retail's TU emitted it; the vftable slot 0 references ??_E as VC7.1's weak-external alias of ??_G.
// Callees: CDynamicObjectHeapBase::CDynamicObjectHeapBase() 0x00F36C60 (landed).
// Layout: Ego_r.pdb CDynamicObjectHeap<N,M>: base CDynamicObjectHeapBase (0x14), FreeList +0x14, StartBlock +0x18 =
//   {CObjectEntry Blocks[529] (0x74 each), NextEntry +0xefcc}, AllowHeapToGrow +0xefd0.
// Shape: the flag, FreeList and StartBlock.NextEntry assigned in the body (scheduled before the vtable store), then the
//   push-front loop as a counted `dec ecx ; jne` with FreeList re-read every iteration.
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

template CDynamicObjectHeap<116, 529>::CDynamicObjectHeap(bool);
