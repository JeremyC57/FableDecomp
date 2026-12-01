// CDynamicObjectHeap<56,16>::Release() -- free every allocator block chained after the heap's embedded start block and empty the free list
// Leaf: ?Release@?$CDynamicObjectHeap@$0DI@$0BA@@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B48E10, length 59 bytes.
// Callees: operator delete @ 0x00BFE9BC (`add esp,4`).
// The manifest label "CQuadTreeElement::RemoveObjectCollections" is propagated and rejected: the body walks the
// chain at +0x398 with each block's next pointer at +0x380 and zeroes +0x14 -- PDB CDynamicObjectHeap<56,16>
// (0x3a0 bytes): FreeList +0x14, StartBlock (CObjectAllocatorBlockEntry: CObjectEntry Blocks[16] of 56 bytes, then
// NextEntry at +0x380) at +0x18, so StartBlock.NextEntry is +0x398; AllowHeapToGrow +0x39c. Ego_r.pdb / FableWin.pdb name
// the private virtual ?Release@?$CDynamicObjectHeap@$0DI@$0BA@@@EAEXXZ; the sibling 0x00B48C70 is the <12,16> twin
// (NextEntry +0xd8 / +0xc0) and the landed CDynamicObjectHeap<56,16>::Allocate (0x00B49660) uses the same offsets.
// Shape: the chain head is tested once on entry, the rotated loop (aligned with `mov edi,edi`) re-reads it, keeps
// the next block in edi across the delete, stores it back and tests it through eax; FreeList is cleared last.
// wfn3 (2026-12-01): the row-local model (Release declared public: ...@@UAEXXZ) replaced by engine/CDynamicObjectHeap.h, whose
//   Release is the PDB's private virtual; the template body is defined here and explicitly instantiated, as the landed
//   destructor row 0x00B49640 does (RN-B3-4's form).
#include "engine/CDynamicObjectHeap.h"

template <long ObjectSize, long BlockCount>
void CDynamicObjectHeap<ObjectSize, BlockCount>::Release()
{
    while (StartBlock.NextEntry) {
        CObjectAllocatorBlockEntry* next = StartBlock.NextEntry->NextEntry;
        delete StartBlock.NextEntry;
        StartBlock.NextEntry = next;
    }
    FreeList = 0;
}

template void CDynamicObjectHeap<56, 16>::Release();
