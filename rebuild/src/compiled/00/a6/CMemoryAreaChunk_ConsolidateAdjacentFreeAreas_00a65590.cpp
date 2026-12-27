// CMemoryAreaChunk::ConsolidateAdjacentFreeAreas -- merge physically adjacent free areas and restart the size-ordered free-list scan.
// Leaf: ?ConsolidateAdjacentFreeAreas@CMemoryAreaChunk@CMemoryAllocatorVariableSize@@QAEXPAVCMemoryArea@2@@Z
// Retail 0x00A65590, 248 bytes.
// Native PDB layouts reused from independently landed Init/RemoveAreaFromFreeList.
// Globals 0x013D28D4 alignment, 0x013D28D8 shift; calls 0x00A65060 unlink and 0x00A650F0 reinsert.
// Naming (ED4, 2026-12-26): 0x013D28D8 / 0x013D28D4 are the protected statics ?CurrentAlignmentShift@CMemoryAllocatorBase@@1KA and
//   ?CurrentAlignment@CMemoryAllocatorBase@@1KA (Ego_r.pdb, FableWin.pdb), stored by the inline SetCurrentAlignment of
//   engine/CMemoryAllocatorBase.h. The row uses the shared class.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOC_FROM_AREA
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_CONSOLIDATEADJACENT
#include "engine/CMemoryAllocatorVariableSize.h"

void CMemoryAllocatorVariableSize::CMemoryAreaChunk::ConsolidateAdjacentFreeAreas(CMemoryArea* input)
{
    CMemoryArea* current = PFirstFreeArea;
    CMemoryArea* area = input;
    while (current) {
        CMemoryArea* next = current->PNextArea;
        if ((char*)area + area->GetTotalSize() == (char*)current) {
            RemoveAreaFromFreeList(area);
            RemoveAreaFromFreeList(current);
            CMemoryArea::Create(area, this, area->GetDataSize() + current->GetTotalSize());
            InsertAreaIntoFreeList(area);
            next = PFirstFreeArea;
        } else if ((char*)current + current->GetTotalSize() == (char*)area) {
            RemoveAreaFromFreeList(area);
            RemoveAreaFromFreeList(current);
            CMemoryArea::Create(current, this, area->GetDataSize() + current->GetTotalSize());
            InsertAreaIntoFreeList(current);
            area = current;
            next = PFirstFreeArea;
        }
        current = next;
    }
}
