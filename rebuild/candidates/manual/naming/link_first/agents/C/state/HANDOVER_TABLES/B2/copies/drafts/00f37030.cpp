// CGPUScratchBufferTextureManager::FreeMemoryPage(long page) -- mark the memory page's resource as none (-1), free every resource entry still listed on the page (each FreeResourceEntry call removes the page's first slot), then push the page index onto FreeTexturePageSlots
// Leaf: ?FreeMemoryPage@CGPUScratchBufferTextureManager@@QAEXJ@Z
// Naming wave 26 (family vlong): the vector is STLport 4.6 std::vector<long, allocator<long> >; its grow-insert 0x00440990 is the
//   protected ?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z (size_type unsigned int; the
//   own row's spelling, c689 queue). Was CLongVector::InsertGrow(..., const SScalarTag&, unsigned long, bool).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F37030, length 140 bytes (+ int3 padding). `ret 4`.
// Callees: CGPUScratchBufferTextureManager::FreeResourceEntry(long) @ 0x00F36F40 (on `this`; Ego_r.pdb
// ?FreeResourceEntry@CGPUScratchBufferTextureManager@@AAEXJ@Z, private, the landed row's Leaf; catalog name "TexturePool_FreeSlot";
// called FreeTextureSlot here until sweep1 2026-10-25, FINDINGS chunk 453;
// it pushes onto FreeTextureSlots +0x34), the retail vector insert-and-grow @ 0x00440990 (InsertGrow(where, value, tag, 1, true)).
// Layout: Ego_r.pdb CGPUScratchBufferTextureManager with retail 12-byte CArrays: Resources +0x04, MemoryPages +0x10, ScratchPools +0x1c,
// FreeTexturePageSlots +0x28, FreeTextureSlots +0x34, ShutdownFlag +0x40 (the landed constructor 0x00F37520 clears exactly +4..+0x40).
// A memory page record is 0x1c bytes: its resource index at +0, its slot vector at +4.
// Shape: STLport `operator[]` as `*(begin() + n)` (the page offset `imul 1Ch` hoisted, MemoryPages' first re-read after every call);
// `size() > 0` is the unsigned `sar 2 ; test ; jbe/ja`; the retail push_back inlined (placement store when there is room, else the
// grow call with the page parameter's own slot as the value and the empty tag in a dead slot), as the landed PushBackConstant family.
// The one push_back calls vector<long>::_M_insert_overflow 0x00440990 with its STLport body in sight (no inline control needed).
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26   // 0x00485FF3
#include "stlport/fable_containers.h"

struct CResourcePage {                     // 0x1c bytes
    long          ResourceIndex;           // +0x00
    std::vector<long>   Slots;                   // +0x04
    unsigned char _pad10[0x0c];
};

struct CResourcePageVector {
    CResourcePage* first;
    CResourcePage* last;
    CResourcePage* end;
    CResourcePage* begin() { return first; }
    CResourcePage& operator[](long n) { return *(begin() + n); }
};

class CGPUScratchBufferTextureManager { public:
    virtual void v00();
    unsigned char       Resources[0x0c];         // +0x04
    CResourcePageVector MemoryPages;             // +0x10
    unsigned char       ScratchPools[0x0c];      // +0x1c
    std::vector<long>         FreeTexturePageSlots;    // +0x28
    std::vector<long>         FreeTextureSlots;        // +0x34
    bool                ShutdownFlag;            // +0x40
    void FreeMemoryPage(long page);
private:
    void FreeResourceEntry(long index);          // 0x00F36F40
};

void CGPUScratchBufferTextureManager::FreeMemoryPage(long page)
{
    MemoryPages[page].ResourceIndex = -1;
    while (MemoryPages[page].Slots.size() > 0)
        FreeResourceEntry(MemoryPages[page].Slots[0]);
    FreeTexturePageSlots.push_back(page);
}