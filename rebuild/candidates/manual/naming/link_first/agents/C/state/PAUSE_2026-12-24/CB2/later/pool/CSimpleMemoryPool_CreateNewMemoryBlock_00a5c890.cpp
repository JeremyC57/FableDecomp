// CSimpleMemoryPool::CreateNewMemoryBlock(unsigned long size) -- allocate a new owning memory block (size + 16-byte area header, 16-aligned), push its whole data as one free area, grow the capacity (when blocks already exist) and link it at the head of the block list
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5C890, length 121 bytes.
// Callees: operator new @ 0x00BFEA1A, operator delete @ 0x00BFE9BC, AllocateAligned @ 0x009F2BE0 / FreeAligned @ 0x009F2B20 (`__fastcall`),
// Reset @ 0x00A5C790; the block deleting dtor 0x00A5C9B0 is slot 0 of CSimpleMemoryPool::CMemoryBlock (vtable 0x0129D568).
// Layout: Ego_r.pdb CSimpleMemoryPool (0x1c: FirstMemoryBlock +4, Capacity +8, GrowthGranularity +0xc, Root CArea +0x10) and
// CMemoryBlock (0x18: CIVCountedPointeeBase {vptr, count +4}, BlockData +8, OwnsData +0xc, BlockSize +0x10, NextBlock +0x14);
// the engine header carries Root as opaque bytes, so this local model spells out CArea {Size, NextFreeArea, Status}.
// Areas carry a 16-byte header; Status 0x61 = free, 0x67 = used. The free-list push is one inline AddFreeArea (Size, Status,
// Next, head) used by every row of the class.
// Shape: the block ctor body stores BlockSize = size + 0x10 first and passes that member to AllocateAligned (ecx reused), OwnsData last; the counted base's count store precedes the vtable store (its inline ctor), the base vptr store is dead and dropped.
// Leaf: ?CreateNewMemoryBlock@CSimpleMemoryPool@@AAEXK@Z
// Shared model for the CSimpleMemoryPool rows (Ego_r.pdb layouts; the engine header's Root is opaque, so a local model is used).
#include "fable_compiler.h"
void* __cdecl operator new(unsigned int size);                     // 0x00BFEA1A
void __cdecl operator delete(void* block);                         // 0x00BFE9BC
class CMemoryAllocator {
public:
    static void* __fastcall AllocateAligned(unsigned long, long);   // 0x009F2BE0
};   // 0x009F2BE0
void __fastcall FreeAligned(void* block);                          // 0x009F2B20

enum EAreaStatus { AREA_FREE = 0x61, AREA_USED = 0x67 };

struct CArea {                                     // 12 bytes; each area has a 16-byte header in the block
    unsigned long Size;                            // +0x00
    CArea*        NextFreeArea;                    // +0x04
    EAreaStatus   Status;                          // +0x08
};

class CIVCountedPointeeBase { public:                     // vtable 0x012354D0
    long m_references;                             // +0x04
    CIVCountedPointeeBase() : m_references(1) {}
    virtual ~CIVCountedPointeeBase() {}
    virtual void Delete() const;

};

struct CMemoryBlock : CIVCountedPointeeBase {      // CSimpleMemoryPool::CMemoryBlock, vtable 0x0129D568, 0x18 bytes
    unsigned char* BlockData;                      // +0x08
    bool           OwnsData;                       // +0x0c
    unsigned long  BlockSize;                      // +0x10
    CMemoryBlock*  NextBlock;                      // +0x14
    CMemoryBlock(unsigned long size)
    {
        BlockSize = size + 0x10;
        NextBlock = 0;
        BlockData = (unsigned char*)CMemoryAllocator::AllocateAligned(BlockSize, 0x10);
        OwnsData = true;
    }
    CMemoryBlock(void* data, unsigned long size)
        : BlockData((unsigned char*)data)
    {
        BlockSize = size;
        NextBlock = 0;
        OwnsData = false;
    }
    virtual ~CMemoryBlock() { if (OwnsData) FreeAligned(BlockData); }

};

class CSimpleMemoryPool { public:
    void*         __vftable;                       // +0x00
    CMemoryBlock* FirstMemoryBlock;                // +0x04
    unsigned long Capacity;                        // +0x08
    unsigned long GrowthGranularity;               // +0x0c
    CArea         Root;                            // +0x10 (Root.NextFreeArea = free list head, +0x14)

    void AddFreeArea(CArea* area, unsigned long size)
    {
        area->Size = size;
        area->Status = AREA_FREE;
        area->NextFreeArea = Root.NextFreeArea;
        Root.NextFreeArea = area;
    }
    void AddBlockArea(CMemoryBlock* block)
    {
        AddFreeArea((CArea*)block->BlockData, block->BlockSize - 0x10);
    }
    FABLE_FORCEINLINE void DeleteBlocks()
    {
        CMemoryBlock* block = FirstMemoryBlock;
        if (block) {
            if (block->OwnsData) {
                do {
                    CMemoryBlock* next = block->NextBlock;
                    delete block;
                    block = next;
                } while (block);
            } else {
                delete block;
            }
            FirstMemoryBlock = 0;
        }
    }
    void Reset();                                  // 0x00A5C790
    void FreeAll();
    void SetMemoryPool(void* data, unsigned long size);
    private:
    void CreateNewMemoryBlock(unsigned long size);
    public:
    void* Allocate(unsigned long size);
};
void CSimpleMemoryPool::CreateNewMemoryBlock(unsigned long size)
{
    CMemoryBlock* block = new CMemoryBlock(size);
    AddBlockArea(block);
    if (FirstMemoryBlock)
        Capacity += size;
    block->NextBlock = FirstMemoryBlock;
    FirstMemoryBlock = block;
}