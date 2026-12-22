// CGPUScratchBufferTextureManager::AddScratchPool(long size) -- append a scratch memory pool (a global-allocator
// buffer of `size` bytes when rendering headless, else an empty pool) and return its index
// Leaf: ?AddScratchPool@CGPUScratchBufferTextureManager@@QAEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F370C0, length 166 bytes (padded to 176), `ret 4`.
// Callees: CMemoryAllocator::Create @ 0x009F2870, CMemoryAllocator::EnterSynchronisation @ 0x009F2000, CMemoryAllocator::InternalAllocate
// @ 0x009F2A40 (alignment/flags 9), CMemoryAllocator::LeaveSynchronisation @ 0x009F2010, the STLport vector<CScratchPool>
// _M_insert_overflow @ 0x00F380E0. Globals: g_HeadlessRendering byte 0x0143E968 (landed 0x00F37440's name), the global
// allocator 0x013CAA90. Graphics layer.
// Retail layout (PDB names; the PDB CArrays are 16 bytes, retail STLport vectors 12): Resources +4, MemoryPages +0x10,
// ScratchPools +0x1C (CScratchPool {Buffer, BufferSize}, 8 bytes), FreeTexturePageSlots +0x28, FreeTextureSlots
// +0x34, ShutdownFlag +0x40.
// Shape: the pool local filled per arm; push_back is the inline STLport form (placement-new null test, the
// overflow helper with the __true_type tag in the dead `size` slot); the index is `size() - 1`.
// NF140 (q4197 / q4198): the allocation is the inline public static CMemoryAllocator::Allocate(size, flags) of engine/CMemoryAllocator.h
// (Ego_r.pdb / FableWin.pdb ?Allocate@CMemoryAllocator@@SIPAXKK@Z, inline in release): ?Create@CMemoryAllocator@@KIXXZ 0x009F2870, the protected
// statics ?EnterSynchronisation@CMemoryAllocator@@KIXXZ 0x009F2000 / ?LeaveSynchronisation@CMemoryAllocator@@KIXXZ 0x009F2010 (both PDBs),
// PMemoryAllocator 0x013CAA90 and InternalAllocate 0x009F2A40, as the landed 0x009A3640 binds them.
// B_SH_VECOVF_POD (2026-12-22): the vector is the shared STLport one, so the growth call binds the home by its name. Bytes unchanged.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryAllocator.h"

extern char g_HeadlessRendering;                    // 0x0143E968

class CGPUScratchBufferTextureManager {
public:
    struct CScratchPool {
        unsigned char* Buffer;
        long BufferSize;
    };
    virtual ~CGPUScratchBufferTextureManager();
    unsigned char _pad04[0x18];
    std::vector<CScratchPool> ScratchPools;       // +0x1C
    long AddScratchPool(long size);
};

long CGPUScratchBufferTextureManager::AddScratchPool(long size)
{
    CScratchPool pool;
    if (g_HeadlessRendering) {
        unsigned char* buffer = (unsigned char*)CMemoryAllocator::Allocate(size, 9);
        pool.Buffer = buffer;
        pool.BufferSize = size;
    } else {
        pool.Buffer = 0;
        pool.BufferSize = 0;
    }
    ScratchPools.push_back(pool);
    return ScratchPools.size() - 1;
}
