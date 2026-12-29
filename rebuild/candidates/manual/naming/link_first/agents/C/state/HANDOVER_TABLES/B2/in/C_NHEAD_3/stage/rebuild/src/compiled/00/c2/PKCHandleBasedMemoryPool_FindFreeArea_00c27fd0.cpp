// PKCHandleBasedMemoryPool::FindFreeArea(long size) -- best-fit search (second pool build): walk the free lists from the size's bucket (size >> 9, capped at 255) upwards and return the smallest free area that holds `size`, stopping early on an exact fit; null when none
// Leaf: ?FindFreeArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@J@Z
// Name: descriptive (libpk has no PDB or RTTI): Ego_r.pdb names this function FindFreeArea in the engine twin, CHandleBasedMemoryPool.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C27FD0, length 116 bytes. No callees.
// This is the 0x00C27xxx-0x00C28xxx copy of the pool (FindLargestFreeArea 0x00C28050, InsertFreeArea 0x00C27EF0
// landed): its free lists sit at +0x3c (one word later than the 0x00A0xxxx build) and the area test has no
// flags byte. Shape: the bucket clamp is a MIN-style ternary that spells `size >> 9` twice (a macro expansion) as the
// loop index initialiser (out-of-line `mov ebx,0FFh ; jmp`); a named bucket local lets VC7.1 test the copy (edx) instead
// of the index (ebx) at the loop entry; best size 0x7fffffff in esi, result in eax re-tested at the outer loop head.
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

PKCHandleBasedMemoryPool::CHeader* PKCHandleBasedMemoryPool::FindFreeArea(long size)
{
    CHeader* best = 0;
    long bestSize = 0x7fffffff;
    for (unsigned long i = ((unsigned long)size >> 9) < 255 ? ((unsigned long)size >> 9) : 255; i < 256 && !best; ++i) {
        for (CHeader* area = FreeLists[i]; area; area = area->NextAvailable) {
            if (size <= area->Size && area->Size < bestSize) {
                bestSize = area->Size;
                best = area;
                if (bestSize == size)
                    break;
            }
        }
    }
    return best;
}
