// Leaf: ?GetTotalMemoryAllocated@CMemoryAllocatorVariableSize@@UAEKXZ
// CMemoryAllocatorVariableSize::GetTotalMemoryAllocated() -- publish the alignment globals, then sum over every chunk: its allocated area headers (count x aligned sizeof(CMemoryArea)), its aligned chunk header and the payload sizes of its allocated areas
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A64DB0, length 100 bytes. No callees (vtable 0x0129DB1C slot 7).
// Globals: current alignment shift 0x013D28D8, alignment 0x013D28D4.
// Layout (PDB): CMemoryAllocatorVariableSize PFirstChunk +0xc1c; CMemoryAreaChunk (variable-size flavour, 0x34) NoAllocatedAreas +8,
//   PNextChunk +0x20, PFirstAllocatedArea +0x30; CMemoryArea (0x20) next at +0, payload size at +0x18.
// Shape: the alignment helper is STATIC and reads the globals just stored, so VC forwards the stored values (shift in ecx,
//   alignment in esi) instead of re-reading the members; both aligned sizes ((n + align - 1) >> shift << shift) are hoisted out of the loop.
// Naming (ED4, 2026-12-26): 0x013D28D8 / 0x013D28D4 are the protected statics ?CurrentAlignmentShift@CMemoryAllocatorBase@@1KA and
//   ?CurrentAlignment@CMemoryAllocatorBase@@1KA (Ego_r.pdb, FableWin.pdb), stored by the inline SetCurrentAlignment of
//   engine/CMemoryAllocatorBase.h. The row uses the shared class.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#include "engine/CMemoryAllocatorVariableSize.h"

unsigned long CMemoryAllocatorVariableSize::GetTotalMemoryAllocated()
{
    SetCurrentAlignment();
    unsigned long total = 0;
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk) {
        unsigned long data = 0;
        for (CMemoryArea* area = chunk->PFirstAllocatedArea; area; area = area->PNextArea)
            data += area->DataSize;
        total += chunk->NoAllocatedAreas * CMemoryArea::GetHeaderSize() + CMemoryAreaChunk::GetHeaderSize() + data;
    }
    return total;
}
