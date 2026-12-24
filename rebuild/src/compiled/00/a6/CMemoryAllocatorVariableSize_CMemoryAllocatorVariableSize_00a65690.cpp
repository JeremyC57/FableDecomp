// CMemoryAllocatorVariableSize::~CMemoryAllocatorVariableSize() -- set the current alignment, then delete every chunk.
// Leaf: ??1CMemoryAllocatorVariableSize@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A65690, 74 bytes; the deleting destructor 0x00A65C60 (slot 15 of the table 0x0129DB1C) calls it.
// Name: Ego_r.pdb and FableWin.pdb. Callee: DeleteChunk 0x00A65390. 0x00A65C60 is a row on this file.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_CTOR
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_DELETECHUNK
#define FABLE_RETAIL_CMEMORYALLOCATORBASE_OPERATOR_NEW
#define FABLE_RETAIL_CMEMORYALLOCATORBASE_OPERATOR_DELETE
#include "engine/CMemoryAllocatorVariableSize.h"

CMemoryAllocatorVariableSize::~CMemoryAllocatorVariableSize()
{
    SetCurrentAlignment();
    while (PFirstChunk)
        DeleteChunk(PFirstChunk);
}
