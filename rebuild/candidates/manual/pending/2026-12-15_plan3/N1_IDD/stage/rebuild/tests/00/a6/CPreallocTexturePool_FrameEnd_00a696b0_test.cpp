// Behaviour test for 0x00A696B0 CPreallocTexturePool::FrameEnd(): it forwards to CResourceList::FrameEnd on the same object (the base is at
// offset 0). The base member is defined here to record the call; the pool member comes from the row's unit object.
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
#include "engine/CPreallocTexturePool.h"
#include <cstdio>
static const void* g_this = 0;
static int g_calls = 0;
void CResourceList::FrameEnd() { g_this = this; ++g_calls; }
int main()
{
    static unsigned long storage[0x54 / 4];
    CPreallocTexturePool* pool = reinterpret_cast<CPreallocTexturePool*>(storage);
    pool->FrameEnd();
    pool->FrameEnd();
    if (g_calls != 2 || g_this != static_cast<const void*>(storage)) { std::printf("00a696b0_TEST FAIL\n"); return 1; }
    std::printf("00a696b0_TEST PASS\n");
    return 0;
}
