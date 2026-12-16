// CMemoryAllocatorFixedSize::Validate(CMemoryAreaChunk* chunk) -- validate every area of one chunk (first at +0x14; the area header's own index at +0, the next index at +1, 0xFF ending the chain; step = (next - index) * the stride at +0xc2c): each payload (header + 4) is checked by the global allocator (0x013CAA90, 0x009F1F40)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A66260, length 64 bytes.
// Leaf: ?Validate@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z
// Naming kit P4A_C7A (PLAN4 C7, PDB-hint; ruling R11 tier B + caller match): ?Validate@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z
//   (protected, the nested CMemoryAllocatorFixedSize::CMemoryAreaChunk) is in the Ego_r and FableWin name sets. Placement: Ego_r object order,
//   name-blind, and the caller match: the landed CMemoryAllocatorFixedSize::Validate() 0x00A663A0 calls this address, and its FableWin proc calls the
//   hint at the same position (0 of 1). Was ...@@QAEXPAUSFixedChunk_00a66260@@@Z; the chunk struct becomes the nested class with the Ego_r.pdb
//   member names it reads (PNextChunk +0x08, PFirstAllocatedArea +0x14; CMemoryAreaChunk is 24 bytes).
// Callees: 0x009F1F40 (thiscall on the global allocator @ 0x013CAA90, one argument). Shape: the area in esi, `this` in edi, the loop head aligned with a `nop`, `ret 4`.
// Naming (NF161, 2026-11-20, q4196): the global allocator 0x013CAA90 is the protected static ?PMemoryAllocator@CMemoryAllocator@@1PAV1@A
//   (Ego_r.pdb / FableWin.pdb / Ego_d.pdb), reached through the public inline ?Get@CMemoryAllocator@@SIPAV1@XZ (FableWin.pdb / Ego_d.pdb) of
//   the shared engine/CMemoryAllocator.h; the empty check 0x009F1F40 is ?InternalValidateArea@CMemoryAllocator@@QAEXPAX@Z (Ego_r.pdb / FableWin.pdb, public; Ego_r donor order
//   GetNoAllocations / SetCurrentTrackingID / GetCurrentTrackingID / InternalValidateArea / InternalValidate = retail 0x009F1F10 / 1F20 / 1F30 /
//   1F40 / 1F50 by body). Was ?ValidateBlock@CMemoryAllocator_00a66260@@QAEXPAX@Z on ?g_pGlobalAllocator_013caa90@@3PAUCMemoryAllocator_00a66260@@A.
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_INTERNALVALIDATEAREA
#include "rebuild_abi.h"
#include "engine/CMemoryAllocator.h"   // NF161 (q4196): was the stand-in CMemoryAllocator_00a66260 + extern g_pGlobalAllocator_013caa90

struct CMemoryAllocatorFixedSize {
    class CMemoryAreaChunk { public:                 // Ego_r.pdb CMemoryAllocatorFixedSize::CMemoryAreaChunk (24 bytes)
        unsigned char      _pad00[8];                // ThisChunkMem, NoAllocatedAreas
        CMemoryAreaChunk*  PNextChunk;               // +0x08
        unsigned char      _pad0c[8];                // PPreviousChunk, PFirstFreeArea
        unsigned char*     PFirstAllocatedArea;      // +0x14 (CMemoryArea*)
    };
    unsigned char _pad00[0xc2c];
    long          m_areaStride;                    // +0xc2c
protected:
    void Validate(CMemoryAreaChunk* chunk);
};

void CMemoryAllocatorFixedSize::Validate(CMemoryAreaChunk* chunk)
{
    unsigned char* area = chunk->PFirstAllocatedArea;
    while (area) {
        CMemoryAllocator::Get()->InternalValidateArea(area + 4);
        unsigned char next = area[1];
        if (next == 0xff)
            break;
        area += (next - area[0]) * m_areaStride;
    }
}