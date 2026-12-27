// CMemoryAllocatorVariableSize::GetAllocationSizeIncludingHeader(void* block) -- publish the alignment to the class statics, then the size (+0x18) of the area header that precedes the block by the aligned header size (`(usage + 0x1f) >> shift << shift`) plus that header size
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A651E0, length 48 bytes.
// Leaf: ?GetAllocationSizeIncludingHeader@CMemoryAllocatorVariableSize@@UAEKPAX@Z
// Shape: `this` moved to eax so the shift count sits in cl, the rounded header size kept in edx for the add, `ret 4`.
// Naming (ED4, 2026-12-26): 0x013D28D8 / 0x013D28D4 are the protected statics ?CurrentAlignmentShift@CMemoryAllocatorBase@@1KA and
//   ?CurrentAlignment@CMemoryAllocatorBase@@1KA (Ego_r.pdb, FableWin.pdb), stored by the inline SetCurrentAlignment of
//   engine/CMemoryAllocatorBase.h. The row uses the shared class.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#include "engine/CMemoryAllocatorVariableSize.h"

unsigned long CMemoryAllocatorVariableSize::GetAllocationSizeIncludingHeader(void* block)
{
    SetCurrentAlignment();
    CMemoryArea* area = (CMemoryArea*)((char*)block - CMemoryArea::GetHeaderSize());
    return area->DataSize + CMemoryArea::GetHeaderSize();
}
