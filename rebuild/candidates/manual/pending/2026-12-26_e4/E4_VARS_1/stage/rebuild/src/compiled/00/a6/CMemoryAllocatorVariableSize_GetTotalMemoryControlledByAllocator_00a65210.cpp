// CMemoryAllocatorVariableSize::GetTotalMemoryControlledByAllocator() -- publish the alignment to the class statics, then sum over the chunks (+0xc1c, next at +0x20) their size (+0) plus the two aligned header sizes (`(usage + 0x33)` and `(usage + 0x1f)`, each `>> shift << shift`)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A65210, length 80 bytes.
// Leaf: ?GetTotalMemoryControlledByAllocator@CMemoryAllocatorVariableSize@@UAEKXZ
// Shape: `this` moved to edx so the shift count sits in cl, the header sum computed once in ecx before the aligned loop, `ret`.
// Naming (ED4, 2026-12-26): 0x013D28D8 / 0x013D28D4 are the protected statics ?CurrentAlignmentShift@CMemoryAllocatorBase@@1KA and
//   ?CurrentAlignment@CMemoryAllocatorBase@@1KA (Ego_r.pdb, FableWin.pdb), stored by the inline SetCurrentAlignment of
//   engine/CMemoryAllocatorBase.h. The row uses the shared class.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#include "engine/CMemoryAllocatorVariableSize.h"

unsigned long CMemoryAllocatorVariableSize::GetTotalMemoryControlledByAllocator()
{
    SetCurrentAlignment();
    unsigned long total = 0;
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk)
        total += chunk->TotalDataSize + CMemoryAreaChunk::GetHeaderSize() + CMemoryArea::GetHeaderSize();   // loop-invariant: hoisted after the entry test
    return total;
}
