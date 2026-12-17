// behaviour test for 0x00AF8B40 CDynamicObjectHeap<116,529>::CDynamicObjectHeap(bool), linked against the built
// constructor: base constructor called once, grow flag stored, block link cleared, all 529 entries on the free list
// (last entry first out). P5C_HEAP_2: the row is on engine/CDynamicObjectHeap.h, so the test is too; the members are read
// at their Ego_r.pdb offsets (FreeList +0x14, StartBlock +0x18, 0x74-byte entries, StartBlock.NextEntry +0xefcc,
// AllowHeapToGrow +0xefd0) since the header keeps them private.
#include <cstdio>
#include <cstdlib>
#include <new>
#include <cstring>
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#include "engine/CDynamicObjectHeap.h"
static int g_baseCalls = 0, g_releaseCalls = 0;
CDynamicObjectHeapBase::CDynamicObjectHeapBase() { AllocCount = 0; TotalAllocatorBlocks = 0; RefCountReleaseEnabled = false; HeapNext = 0; ++g_baseCalls; }
CDynamicObjectHeapBase::~CDynamicObjectHeapBase() { }
template <> void CDynamicObjectHeap<116, 529>::Release() { ++g_releaseCalls; }   // the built object's inline destructor calls it

typedef CDynamicObjectHeap<116, 529> THeap;
static unsigned char* at(void* h, unsigned long off) { return (unsigned char*)h + off; }
static void* entry(void* h, long i) { return at(h, 0x18 + i * 0x74); }
int main()
{
    if (sizeof(THeap) != 0xefd4) { std::printf("00af8b40_TEST FAIL layout\n"); return 1; }
    void* mem = std::malloc(sizeof(THeap));
    std::memset(mem, 0xCD, sizeof(THeap));
    THeap* h = new (mem) THeap(true);
    bool ok = g_baseCalls == 1 && *at(h, 0xefd0) == 1 && *(void**)at(h, 0xefcc) == 0
        && *(void**)at(h, 0x14) == entry(h, 528) && *(void**)entry(h, 0) == 0;
    long n = 0;
    for (void* e = *(void**)at(h, 0x14); e && n < 1000; e = *(void**)e) {
        if (e != entry(h, 528 - n)) ok = false;
        ++n;
    }
    if (n != 529) ok = false;
    h->~THeap();
    if (g_releaseCalls != 1) ok = false;
    THeap* g = new (mem) THeap(false);
    if (*at(g, 0xefd0) != 0 || g_baseCalls != 2) ok = false;
    g->~THeap();
    std::free(mem);
    if (!ok) { std::printf("00af8b40_TEST FAIL\n"); return 1; }
    std::printf("00af8b40_TEST PASS\n");
    return 0;
}
