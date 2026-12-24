// CMemoryAllocatorFixedSize::Allocate(unsigned long) -- hands out an area of the current chunk
// Leaf: ?Allocate@CMemoryAllocatorFixedSize@@UAEPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A66450.
// Unit: the chunk-list half of retail's CMemoryAllocatorFixedSize unit, in retail's order: RemoveChunkFromList 0x00A65E70, InsertChunkAtListHead 0x00A65EC0,
//   InsertChunkAtListTail 0x00A65F00, DeleteChunk 0x00A66160, Deallocate 0x00A662A0, NewChunk 0x00A663D0, Allocate 0x00A66450. The other six rows include this file.
// Names: Ego_r.pdb has all seven with the nested types CMemoryArea and CMemoryAreaChunk; the class, its two nested records and the protected methods stand in
//   engine/CMemoryAllocatorFixedSize.h (opt-ins _CLASS and _CHUNKS).
// Shape: retail calls the three list functions from Deallocate and Allocate (auto_inline off keeps the calls) but has the insertion expanded in NewChunk and the
//   removal expanded in DeleteChunk; both are written out there.
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATORFIXEDSIZE_CLASS
#define FABLE_RETAIL_CMEMORYALLOCATORFIXEDSIZE_CHUNKS
#include "fable_compiler.h"
#include "engine/CMemoryAllocatorFixedSize.h"
#include "engine/CMemoryAllocator.h"
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();                                    // IAT 0x0143FD3C
extern "C" __declspec(dllimport) int __stdcall HeapFree(void* heap, unsigned long flags, void* mem);   // IAT 0x0143FE8C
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
void CMemoryAllocatorFixedSize::DeleteChunk(CMemoryAreaChunk* chunk)              // 0x00A66160: retail has the list removal expanded here
{
    if (PCurrentAllocatorChunk == chunk)
        PCurrentAllocatorChunk = 0;
    if (chunk->PNextChunk)
        chunk->PNextChunk->PPreviousChunk = chunk->PPreviousChunk;
    if (chunk->PPreviousChunk)
        chunk->PPreviousChunk->PNextChunk = chunk->PNextChunk;
    if (PFirstChunk == chunk)
        PFirstChunk = chunk->PNextChunk;
    if (PLastChunk == chunk)
        PLastChunk = chunk->PPreviousChunk;
    HeapFree(GetProcessHeap(), 1, chunk->ThisChunkMem);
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
CMemoryAllocatorFixedSize::CMemoryAreaChunk* CMemoryAllocatorFixedSize::NewChunk()   // 0x00A663D0: the insertion at the head is expanded here
{
    void* mem;
    if (InternalAlloc(ChunkSize, &mem)) {
        CMemoryAreaChunk* chunk = CreateChunk(mem);
        chunk->PNextChunk = PFirstChunk;
        if (PFirstChunk)
            PFirstChunk->PPreviousChunk = chunk;
        chunk->PPreviousChunk = 0;
        if (!PFirstChunk)
            PLastChunk = chunk;
        PFirstChunk = chunk;
        ++NoEmptyChunks;
        return chunk;
    }
    CMemoryAllocator::Get()->OnFailedAllocation();
    return 0;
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
