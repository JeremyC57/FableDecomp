// Behaviour test for 0x00A696C0 CPreallocTexturePool::GetTextureCount() const: it returns Count (+0x3C). CResourceList::FrameEnd is
// defined here only so the row's unit object (which also holds FrameEnd) links.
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
void CResourceList::FrameEnd() { }
int main()
{
    static unsigned long storage[0x54 / 4];
    const CPreallocTexturePool* pool = reinterpret_cast<const CPreallocTexturePool*>(storage);
    storage[0x3c / 4] = 7;
    unsigned long a = pool->GetTextureCount();
    storage[0x3c / 4] = 0;
    unsigned long b = pool->GetTextureCount();
    if (a != 7 || b != 0) { std::printf("00a696c0_TEST FAIL\n"); return 1; }
    std::printf("00a696c0_TEST PASS\n");
    return 0;
}
