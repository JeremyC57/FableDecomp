// Behaviour test for 0x00C27FD0: the smallest area that holds the size is found, from its bucket upwards; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_FindFreeArea_00c27fd0.cpp"


static CHeader g_area[8]; static PKCHandleBasedMemoryPool* g_pool;
static void Link(int bucket, int i, long size, int next) { g_area[i].Size = size; g_area[i].NextAvailable = next < 0 ? 0 : &g_area[next]; if (bucket >= 0) g_pool->FreeLists[bucket] = &g_area[i]; }
static bool Finds(long size, CHeader* area) { return g_pool->FindFreeArea(size) == area; }
int main()
{
    int ok = 1;
    PKCHandleBasedMemoryPool* pool = (PKCHandleBasedMemoryPool*)std::calloc(1, sizeof(PKCHandleBasedMemoryPool));   // no constructor: the members are set by hand
    CHeader a, b, c, d; std::memset(&a, 0, sizeof a); b = c = d = a;
    a.Size = 700; b.Size = 600; c.Size = 520; d.Size = 200000;
    a.NextAvailable = &b; b.NextAvailable = &c; pool->FreeLists[1] = &a; pool->FreeLists[255] = &d;
    if (pool->FindFreeArea(550) != &b || pool->FindFreeArea(520) != &c || pool->FindFreeArea(650) != &a) ok = 0;
    if (pool->FindFreeArea(1000) != &d || pool->FindFreeArea(150000) != &d || pool->FindFreeArea(300000) != 0) ok = 0;
    if (pool->FindFreeArea(10) != &c) ok = 0;               // an empty bucket: the next one
    g_pool = (PKCHandleBasedMemoryPool*)std::calloc(1, sizeof(PKCHandleBasedMemoryPool));
    if (!Finds(100, 0)) ok = 0;                             // an empty pool
    Link(0, 0, 300, 1); Link(-1, 1, 150, 2); Link(-1, 2, 120, -1);
    if (!Finds(100, &g_area[2]) || !Finds(150, &g_area[1]) || !Finds(301, 0)) ok = 0;    // the best fit; an exact fit; too large
    Link(3, 3, 1700, 4); Link(-1, 4, 1600, -1); Link(5, 5, 2600, -1);
    if (!Finds(1550, &g_area[4]) || !Finds(1650, &g_area[3]) || !Finds(1800, &g_area[5]) || !Finds(1000, &g_area[4])) ok = 0;   // the best of the first bucket that fits, or a later bucket
    Link(255, 6, 0x7ffffff0, -1);
    if (!Finds(0x10000000, &g_area[6]) || !Finds(0x7ffffff1, 0)) ok = 0;                  // the bucket is capped at 255
    Link(255, 7, 0x7fffffff, -1);
    if (!Finds(0x20000000, 0)) ok = 0;                      // a size of 0x7fffffff is never better than the start value
    std::printf(ok ? "00c27fd0_TEST PASS\n" : "00c27fd0_TEST FAIL\n");
    return ok ? 0 : 1;
}
