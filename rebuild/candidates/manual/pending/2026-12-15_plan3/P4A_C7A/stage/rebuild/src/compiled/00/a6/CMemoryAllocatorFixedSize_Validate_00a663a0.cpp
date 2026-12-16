// CMemoryAllocatorFixedSize::Validate() -- validate every chunk of the list (+0xc1c, next at +8) through the per-chunk Validate (0x00A66260)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A663A0, length 48 bytes.
// Leaf: ?Validate@CMemoryAllocatorFixedSize@@UAEXXZ
// Callees: Validate(chunk) @ 0x00A66260. Shape: the chunk in esi, `this` in edi, the loop head aligned with `mov edi,edi`, `ret`.

struct CMemoryAllocatorFixedSize {
    class CMemoryAreaChunk { public:                 // Ego_r.pdb CMemoryAllocatorFixedSize::CMemoryAreaChunk (24 bytes)
        unsigned char      _pad00[8];                // ThisChunkMem, NoAllocatedAreas
        CMemoryAreaChunk*  PNextChunk;               // +0x08
        unsigned char      _pad0c[8];                // PPreviousChunk, PFirstFreeArea
        unsigned char*     PFirstAllocatedArea;      // +0x14 (CMemoryArea*)
    };
    virtual void v000();
    unsigned char        _pad04[0xc1c - 4];
    CMemoryAreaChunk*    PFirstChunk;              // +0xc1c
protected:
    void Validate(CMemoryAreaChunk* chunk);        // 0x00A66260 ?Validate@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z (protected; P4A_C7A: was QAE on SFixedChunk_00a663a0)
public:
    virtual void Validate();
};

void CMemoryAllocatorFixedSize::Validate()
{
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk)
        Validate(chunk);
}