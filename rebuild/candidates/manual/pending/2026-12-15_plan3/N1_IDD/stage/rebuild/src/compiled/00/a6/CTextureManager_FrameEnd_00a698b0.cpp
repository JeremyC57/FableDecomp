// CTextureManager::FrameEnd() -- ends the frame on every preallocated texture pool, then clears the per-pool failed-allocation counters
// Leaf: ?FrameEnd@CTextureManager@@QAEXXZ
// Retail: Fable.exe @ 0x00A698B0, 56 bytes (+ int3 padding). Callee: CResourceList::FrameEnd @ 0x009FC150, reached through the inlined
// CPreallocTexturePool::FrameEnd (FableWin 0x03186620: a 19-byte forwarder to CResourceList::FrameEnd; Ego_r 0x00B7CE20 `jmp`, and
// Ego_r's CTextureManager::FrameEnd 0x00B7D5B0 also calls CResourceList::FrameEnd directly) on each 0x54-byte pool.
// Layout: the retail CTextureManager is 0x40 bytes shorter than the PDB header (engine/CTextureManager.h): the pool
// stride is 0x54 (header 0x58), so FailedAllocations is at +0x58c (header +0x5cc). Modelled locally with the real names.
// Shape: a counted loop over PreallocPools (pointer strength-reduced in ebx, PoolCount re-read every pass because the
// call may change it), then a zero-fill loop over FailedAllocations[0..PoolCount) that VC7.1 turns into `rep stosd`.
// The fill loop needs the count AND the array pointer in named locals: with `FailedAllocations[i] = 0` against the
// member count the stores alias PoolCount (a real loop re-reading it); with only the count local the `lea edi` is
// scheduled after the `jbe` guard instead of between `test ecx,ecx` and `jbe` as retail.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_FRAME_END_PASS33
#define FABLE_RETAIL_CPREALLOCTEXTUREPOOL_FRAMEEND
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_TEXTURE_MIP_REDUCE_PASS29
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CTEXTUREMANAGER_ALLOCATETEXTURE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CPreallocTexturePool.h"        // : CResourceList, 0x54 bytes

// The pool members of this unit (lib_texture_manager_2.cpp), out of line and ahead of their caller, as both PDBs place them: retail keeps
// their bodies (0x00A696B0 `jmp 0x009FC150`, 0x00A696C0) and /O2 inlines FrameEnd into CTextureManager::FrameEnd below, which therefore
// calls CResourceList::FrameEnd 0x009FC150 directly. Rows 0x00A696B0 / 0x00A696C0 are Option S thin rows of this unit.
void CPreallocTexturePool::FrameEnd()
{
    CResourceList::FrameEnd();
}

unsigned long CPreallocTexturePool::GetTextureCount() const
{
    return Count;
}

class CTextureManager { public:
    void*                __vftable;                    // +0x00
    bool                 Initialised;                  // +0x04
    unsigned long        PoolCount;                    // +0x08
    unsigned long        PreallocSizes[16];            // +0x0c
    CPreallocTexturePool PreallocPools[16];            // +0x4c (retail stride 0x54)
    unsigned long        FailedAllocations[16];        // +0x58c
    long                 BufferSize;                   // +0x5cc
    void*                TextureBuffer;                // +0x5d0
    void FrameEnd();
};

void CTextureManager::FrameEnd()
{
    unsigned long i;
    for (i = 0; i < PoolCount; ++i)
        PreallocPools[i].FrameEnd();
    unsigned long count = PoolCount;
    unsigned long* failed = FailedAllocations;
    for (i = 0; i < count; ++i)
        failed[i] = 0;
}