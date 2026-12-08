// Behaviour test for std::fill<PKCHandleBasedMemoryPool::CHandleInfo*, CHandleInfo> @ 0x00C28FA0: every element of [_First, _Last)
// takes _Val; an empty range writes nothing.
#include <stdio.h>
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"

typedef PKCHandleBasedMemoryPool::CHandleInfo Handle;
Handle::CHandleInfo() : NextUnusedHandle(-1) { }

int main()
{
    Handle buf[5];
    Handle v; v.NextUnusedHandle = 7;
    std::fill(buf, buf + 5, v);
    int ok = 1;
    for (int i = 0; i < 5; ++i) if (buf[i].NextUnusedHandle != 7) ok = 0;

    Handle buf2[3];
    for (int i = 0; i < 3; ++i) buf2[i].NextUnusedHandle = 42;
    Handle v2; v2.NextUnusedHandle = 99;
    std::fill(buf2, buf2, v2);
    for (int i = 0; i < 3; ++i) if (buf2[i].NextUnusedHandle != 42) ok = 0;

    if (ok) printf("FILL_OK\n");
    else printf("FILL_BAD\n");
    return 0;
}
