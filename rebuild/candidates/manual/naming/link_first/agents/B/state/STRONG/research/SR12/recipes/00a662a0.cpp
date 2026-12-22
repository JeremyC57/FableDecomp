// Leaf: ?Deallocate@CMemoryAllocatorFixedSize@@UAEXPAX@Z
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATORFIXEDSIZE_CLASS
#define FABLE_RETAIL_CMEMORYALLOCATORFIXEDSIZE_CHUNKS
#include "fable_compiler.h"
#include "engine/CMemoryAllocatorFixedSize.h"
#pragma auto_inline(off)

void CMemoryAllocatorFixedSize::RemoveChunkFromList(CMemoryAreaChunk* chunk)      // 0x00A65E70
{
    if (chunk->PNextChunk)
        chunk->PNextChunk->PPreviousChunk = chunk->PPreviousChunk;
    if (chunk->PPreviousChunk)
        chunk->PPreviousChunk->PNextChunk = chunk->PNextChunk;
    if (PFirstChunk == chunk)
        PFirstChunk = chunk->PNextChunk;
    if (PLastChunk == chunk)
        PLastChunk = chunk->PPreviousChunk;
}
void CMemoryAllocatorFixedSize::InsertChunkAtListHead(CMemoryAreaChunk* chunk)    // 0x00A65EC0
{
    chunk->PNextChunk = PFirstChunk;
    if (PFirstChunk)
        PFirstChunk->PPreviousChunk = chunk;
    chunk->PPreviousChunk = 0;
    CMemoryAreaChunk* first = PFirstChunk;
    PFirstChunk = chunk;
    if (!first)
        PLastChunk = chunk;
}
void CMemoryAllocatorFixedSize::InsertChunkAtListTail(CMemoryAreaChunk* chunk)    // 0x00A65F00
{
    chunk->PPreviousChunk = PLastChunk;
    if (PLastChunk)
        PLastChunk->PNextChunk = chunk;
    chunk->PNextChunk = 0;
    CMemoryAreaChunk* last = PLastChunk;
    PLastChunk = chunk;
    if (!last)
        PFirstChunk = chunk;
}
void CMemoryAllocatorFixedSize::Deallocate(void* p)                               // 0x00A662A0
{
    CMemoryArea* a = (CMemoryArea*)p - 1;
    CMemoryAreaChunk* c = !a ? 0 : (CMemoryAreaChunk*)((char*)a - a->AreaID * StatAreaSize - ChunkHeaderSize);
    if (a->PreviousAreaID != 255) {
        a->GetPrevious(StatAreaSize)->SetNextAreaID(a->NextAreaID);
    } else
        c->PFirstAllocatedArea = a->NextAreaID != 255 ? (CMemoryArea*)((char*)a + (a->NextAreaID - a->AreaID) * StatAreaSize) : 0;
    if (a->NextAreaID != 255)
        a->GetNext(StatAreaSize)->SetPreviousAreaID(a->PreviousAreaID);
    if (c->PFirstFreeArea) {
        c->PFirstFreeArea->PreviousAreaID = a->AreaID;
        a->NextAreaID = c->PFirstFreeArea->AreaID;
    } else
        a->NextAreaID = 255;
    c->PFirstFreeArea = a;
    --c->NoAllocatedAreas;
    if (NoAreasPerChunk - c->NoAllocatedAreas == 1 && PFirstChunk != c) {
        RemoveChunkFromList(c);
        InsertChunkAtListHead(c);
    }
    if (c->NoAllocatedAreas == 0 && ++NoEmptyChunks > 1)
        DeleteChunk(c);
}
void* CMemoryAllocatorFixedSize::Allocate(unsigned long)                          // 0x00A66450
{
    if (!PCurrentAllocatorChunk || NoAreasPerChunk - PCurrentAllocatorChunk->NoAllocatedAreas == 0) {
        PCurrentAllocatorChunk = PFirstChunk;
        if (!PCurrentAllocatorChunk || NoAreasPerChunk - PCurrentAllocatorChunk->NoAllocatedAreas == 0) {
            NewChunk();
            PCurrentAllocatorChunk = PFirstChunk;
        }
    }
    CMemoryAreaChunk* c = PCurrentAllocatorChunk;
    CMemoryArea* a = c->PFirstFreeArea;
    long previous = c->NoAllocatedAreas;
    if (a) {
        c->PFirstFreeArea = a->NextAreaID != 255 ? (CMemoryArea*)((char*)a + (a->NextAreaID - a->AreaID) * StatAreaSize) : 0;
        if (c->PFirstAllocatedArea) {
            a->NextAreaID = c->PFirstAllocatedArea->AreaID;
            c->PFirstAllocatedArea->PreviousAreaID = a->AreaID;
        } else
            a->NextAreaID = 255;
        c->PFirstAllocatedArea = a;
        ++c->NoAllocatedAreas;
        a->PreviousAreaID = 255;
        if (!previous)
            --NoEmptyChunks;
        if (NoAreasPerChunk - PCurrentAllocatorChunk->NoAllocatedAreas == 0) {
            RemoveChunkFromList(PCurrentAllocatorChunk);
            InsertChunkAtListTail(PCurrentAllocatorChunk);
        }
        PCurrentAllocatorChunk = PFirstChunk;
        return a + 1;
    }
    return 0;
}
