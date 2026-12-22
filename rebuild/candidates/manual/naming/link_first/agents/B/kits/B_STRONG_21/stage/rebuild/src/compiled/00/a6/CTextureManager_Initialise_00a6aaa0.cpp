// CTextureManager::Initialise(const CArray<CTextureManagerPoolInfo>& pools) -- once only: size one preallocation pool per spec (texture byte size x count), sort the pools by texture size, total the buffer and initialise each pool
// Leaf: ?Initialise@CTextureManager@@QAEXABV?$CArray@VCTextureManagerPoolInfo@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A6AAA0, 304 bytes (+16 int3), `ret 4`. RENDER LAYER (texture pools).
// Callees: the (size, count) array's sized constructor @ 0x00A6B620 (manifest "CSimpleMemoryPool::New<...>" is
//   propagated), CalculateTextureSize(unsigned long, unsigned long, bool, const CPixelFormat*) @ 0x00A698F0 (`__fastcall`),
//   the pair sort @ 0x00A6C080 (`__fastcall` first/last), CPreallocTexturePool::Initialise(unsigned long, unsigned long,
//   unsigned long) @ 0x00A6A540, free @ 0x00BFEA14 (the array's inline destructor).
// Layout: retail CTextureManager (see the landed GetPoolIndex 0x00A69730): Initialised +0x04, PoolCount +0x08,
//   PreallocSizes[16] +0x0C, PreallocPools[16] +0x4C (0x54-byte CPreallocTexturePool, PDB 0x58), FailedAllocations[16]
//   +0x58C, BufferSize +0x5CC
//   (PDB +0x60C). A pool info is 20 bytes
//   {Width, Height, CPixelFormat Format, bool MipMapped, Count}.
// Shape: PoolCount = specs.size() (the /20 magic multiply); specs[i] re-reads the vector's start each pass; the sizes
//   array is a frame object freed at the end; the two pool loops are separate `for` statements over PoolCount; the
//   totals loop reads the entry's size AND count into named locals before the PreallocSizes store (reading the count
//   after the store forces a reload past the possible alias and recolours this/specs and the zero register).
// B_STRONG_21 (2026-12-22): the row-local vector and pool types are replaced by engine/CTextureManager.h and the shared vector; 0x00A6B620 and 0x00A6C080 are called under the home rows' own names.
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_SIZECTOR_VISIBLE_NOINLINE
#define FABLE_RETAIL_STLP_SORT2_FASTCALL
#define FABLE_RETAIL_CTEXTUREMANAGER_INITIALISE
#define FABLE_RETAIL_CTEXTUREMANAGER_ALLOCATETEXTURE
#define FABLE_RETAIL_CTEXTUREMANAGER_POOL_INITIALISE
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CPixelFormat.h"
#include "engine/CArray.h"
#include "engine/CTextureManager.h"

void CTextureManager::Initialise(const CArray<CTextureManagerPoolInfo>& pools)
{
    if (Initialised)
        return;
    PoolCount = pools.size();
    std::vector<std::pair<unsigned long, unsigned long> > sizes(PoolCount);
    for (unsigned long i = 0; i < PoolCount; ++i) {
        const CTextureManagerPoolInfo& pool = pools[i];
        sizes[i].first = CalculateTextureSize(pool.Width, pool.Height, pool.UseMipmaps, pool.PixelFormat);
        sizes[i].second = pool.Count;
    }
    std::sort(sizes.begin(), sizes.end());
    BufferSize = 0;
    for (unsigned long i = 0; i < PoolCount; ++i) {
        unsigned long size = sizes[i].first;
        unsigned long count = sizes[i].second;
        PreallocSizes[i] = size;
        BufferSize += count * size;
    }
    for (unsigned long i = 0; i < PoolCount; ++i) {
        unsigned long size = sizes[i].first;
        PreallocPools[i].Initialise(i, size, sizes[i].second);
        PreallocSizes[i] = size;
    }
    Initialised = true;
}
