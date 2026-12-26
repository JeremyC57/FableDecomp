// CMemoryAllocatorVariableSize::GetAllAllocatedAreas(void**, unsigned long) -- fill an array with the data start of every allocated area of every chunk; returns the count
// Leaf: ?GetAllAllocatedAreas@CMemoryAllocatorVariableSize@@UAEKPAPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A65260, 112 bytes (padding included).
// Shape: the alignment globals (0x013D28D8 shift, 0x013D28D4 alignment) are refreshed, then a nested
// walk over PFirstChunk (+0xc1c) / PNextChunk (+0x20) and each chunk's PFirstAllocatedArea (+0x30) /
// PNextArea list; each entry is GetDataStart(area) = area + GetHeaderSize() (32 rounded up) computed
// from the globals, which are re-read after every array store (the store may alias them). The
// capacity argument is not checked by this build.
// Naming (ED4, 2026-12-26): 0x013D28D8 / 0x013D28D4 are the protected statics ?CurrentAlignmentShift@CMemoryAllocatorBase@@1KA and
//   ?CurrentAlignment@CMemoryAllocatorBase@@1KA (Ego_r.pdb, FableWin.pdb), stored by the inline SetCurrentAlignment of
//   engine/CMemoryAllocatorBase.h. The row uses the shared class.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#include "engine/CMemoryAllocatorVariableSize.h"

unsigned long CMemoryAllocatorVariableSize::GetAllAllocatedAreas(void** areas, unsigned long maxAreas)
{
    SetCurrentAlignment();
    unsigned long count = 0;
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk) {
        for (CMemoryArea* area = chunk->PFirstAllocatedArea; area; area = area->PNextArea)
            areas[count++] = area->GetDataStart();
    }
    return count;
}
