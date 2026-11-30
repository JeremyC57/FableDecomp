// CHandleBasedMemoryPool::UpdateLargestFreeArea() -- recompute LargestFreeArea: walk the size buckets downwards from the current largest's bucket to the first non-empty one and take the biggest area in it; zero when every bucket is empty
// Leaf: ?UpdateLargestFreeArea@CHandleBasedMemoryPool@@AAEXXZ
// NF547 (2026-11-30; item 3 of NF545's screen, port_onto_header R522-7): was ?UpdateLargestFreeArea@CHandleBasedMemoryPool_Methods@@QAEXXZ
//   (a row-local `_Methods` carrier on the flat class, with a row-local CHeader); now the private member of the real class in
//   engine/CHandleBasedMemoryPool.h (FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG, the preamble of the landed PartialDefragment 0x00A02DF0,
//   which calls this function): the PDB nested CHandleBasedMemoryPool::CHeader (Size +0x08, NextAvailable +0x14 = the row-local
//   Size / PNextFree). Ego_r.pdb / FableWin.pdb ?UpdateLargestFreeArea@CHandleBasedMemoryPool@@AAEXXZ. Body unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A01F80, length 85 bytes.
// Callees: none. Shape: the bucket index unsigned-capped then walked as a signed counter (`test eax,eax ; jl`) alongside a strength-reduced bucket pointer (`sub edx,4`), the found bucket re-read
// by index, the running maximum in esi (`cmp esi,edx ; jge`), the zero store on the empty path.
// Model: engine/CHandleBasedMemoryPool.h (LargestFreeArea +0x1c, FreeLists[256] +0x38 agree with the bytes).
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#include "engine/CHandleBasedMemoryPool.h"

void CHandleBasedMemoryPool::UpdateLargestFreeArea()
{
    unsigned long bucket = (unsigned long)LargestFreeArea >> 9;
    if (bucket >= 255)
        bucket = 255;
    for (long index = (long)bucket; index >= 0; --index) {
        if (FreeLists[index]) {
            long largest = 0;
            for (CHeader* area = FreeLists[index]; area; area = area->NextAvailable) {
                if (largest < area->Size)
                    largest = area->Size;
            }
            LargestFreeArea = largest;
            return;
        }
    }
    LargestFreeArea = 0;
}
