// CMemoryAllocatorVariableSize::GetNoAllocatedAreas() -- publish the alignment shift and the alignment (+0xc18 / +0xc14) to the class statics (0x013D28D8 / 0x013D28D4), walk the chunk list (+0xc1c, next at +0x20) without counting anything, and return 0 (the per-chunk count was compiled out)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A64560, length 48 bytes.
// Leaf: ?GetNoAllocatedAreas@CMemoryAllocatorVariableSize@@UAEKXZ
// Shape: no frame, the empty walk kept (`mov eax,[eax+20h] ; test ; jne`), `xor eax,eax ; ret`.
// Naming (ED4, 2026-12-26): 0x013D28D8 / 0x013D28D4 are the protected statics ?CurrentAlignmentShift@CMemoryAllocatorBase@@1KA and
//   ?CurrentAlignment@CMemoryAllocatorBase@@1KA (Ego_r.pdb, FableWin.pdb), stored by the inline SetCurrentAlignment of
//   engine/CMemoryAllocatorBase.h. The row uses the shared class.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#include "engine/CMemoryAllocatorVariableSize.h"

unsigned long CMemoryAllocatorVariableSize::GetNoAllocatedAreas()
{
    SetCurrentAlignment();
    unsigned long total = 0;
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk)
        total += 0;
    return total;
}
