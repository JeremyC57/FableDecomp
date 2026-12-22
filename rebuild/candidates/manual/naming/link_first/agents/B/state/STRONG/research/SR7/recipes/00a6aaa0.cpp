// Leaf: ?Initialise@CTextureManager@@QAEXABV?$CArray@VCTextureManagerPoolInfo@@@@@Z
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
