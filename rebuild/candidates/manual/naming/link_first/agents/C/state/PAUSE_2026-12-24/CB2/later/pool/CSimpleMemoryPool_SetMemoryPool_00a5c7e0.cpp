// CSimpleMemoryPool::SetMemoryPool(void* data, unsigned long size) -- reset the pool and adopt a caller-owned buffer as its single (non-owning) block: the whole buffer becomes one free area and the capacity is size minus one header
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5C7E0, length 103 bytes.
// Callees: operator new @ 0x00BFEA1A, operator delete @ 0x00BFE9BC, AllocateAligned @ 0x009F2BE0 / FreeAligned @ 0x009F2B20 (`__fastcall`),
// Reset @ 0x00A5C790; the block deleting dtor 0x00A5C9B0 is slot 0 of CSimpleMemoryPool::CMemoryBlock (vtable 0x0129D568).
// Layout: Ego_r.pdb CSimpleMemoryPool (0x1c: FirstMemoryBlock +4, Capacity +8, GrowthGranularity +0xc, Root CArea +0x10) and
// CMemoryBlock (0x18: CIVCountedPointeeBase {vptr, count +4}, BlockData +8, OwnsData +0xc, BlockSize +0x10, NextBlock +0x14);
// the engine header carries Root as opaque bytes, so this local model spells out CArea {Size, NextFreeArea, Status}.
// Areas carry a 16-byte header; Status 0x61 = free, 0x67 = used. The free-list push is one inline AddFreeArea (Size, Status,
// Next, head) used by every row of the class.
// Shape: the non-owning block ctor puts BlockData in the initialiser list (stored before the count/vptr) and BlockSize, NextBlock, OwnsData in the body (retail store order); new's null result falls into the unconditional AddFreeArea.
// Leaf: SetMemoryPool
// Shared model for the CSimpleMemoryPool rows (Ego_r.pdb layouts; the engine header's Root is opaque, so a local model is used).
#include "fable_compiler.h"
void* __cdecl operator new(unsigned int size);                     // 0x00BFEA1A
void __cdecl operator delete(void* block);                         // 0x00BFE9BC
void* __fastcall AllocateAligned(unsigned long size, unsigned long alignment);   // 0x009F2BE0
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
        BlockData = (unsigned char*)AllocateAligned(BlockSize, 0x10);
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
    void CreateNewMemoryBlock(unsigned long size);
    void* Allocate(unsigned long size);
};
void CSimpleMemoryPool::SetMemoryPool(void* data, unsigned long size)
{
    Reset();
    FirstMemoryBlock = new CMemoryBlock(data, size);
    AddBlockArea(FirstMemoryBlock);
    Capacity = size - 0x10;
}