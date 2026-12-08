// Behaviour test for std::_Uninit_copy<CHandleInfo*, CHandleInfo*, allocator<CHandleInfo> > @ 0x00C29340 on the genuine VS .NET 2003
// <memory>: [_First, _Last) is constructed at _Dest through the allocator and the advanced _Dest comes back; an empty range copies nothing.
#include <cstdio>
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"

typedef PKCHandleBasedMemoryPool::CHandleInfo Handle;
Handle::CHandleInfo() : NextUnusedHandle(-1) { }

int main()
{
    Handle src[3];
    Handle dst[4];
    for (int i = 0; i < 3; ++i) src[i].NextUnusedHandle = 0xA0 + i;
    dst[3].NextUnusedHandle = 0x55;
    std::allocator<Handle> al;
    Handle* r = std::_Uninit_copy(src, src + 3, dst, al, std::_Nonscalar_ptr_iterator_tag());
    bool ok = r == dst + 3 && dst[3].NextUnusedHandle == 0x55;
    for (int k = 0; k < 3; ++k)
        if (dst[k].NextUnusedHandle != 0xA0 + k) ok = false;
    if (std::_Uninit_copy(src + 1, src + 1, dst, al, std::_Nonscalar_ptr_iterator_tag()) != dst) ok = false;
    if (!ok) { std::printf("00c29340_TEST FAIL\n"); return 1; }
    std::printf("00c29340_TEST PASS\n");
    return 0;
}
