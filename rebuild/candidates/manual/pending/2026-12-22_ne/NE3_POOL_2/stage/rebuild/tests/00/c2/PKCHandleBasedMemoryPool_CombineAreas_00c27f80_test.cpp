// Behaviour test for 0x00C27F80: both areas leave their lists, the second joins the first, which is inserted again and returned; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_CombineAreas_00c27f80.cpp"

static CHeader* g_args[8]; static int g_n = 0;
void PKCHandleBasedMemoryPool::RemoveFreeArea(CHeader* area) { g_args[g_n++] = area; area->Status = 0; }
void PKCHandleBasedMemoryPool::InsertFreeArea_00c27ef0(CHeader* area) { g_args[g_n++] = area; }
int main()
{
    int ok = 1;
    PKCHandleBasedMemoryPool* pool = (PKCHandleBasedMemoryPool*)std::calloc(1, sizeof(PKCHandleBasedMemoryPool));   // no constructor: the members are set by hand
    CHeader a, b, c; std::memset(&a, 0, sizeof a); std::memset(&b, 0, sizeof b); std::memset(&c, 0, sizeof c);
    a.Size = 100; b.Size = 50; a.NextContiguous = &b; b.PrevContiguous = &a; b.NextContiguous = &c; c.PrevContiguous = &b; c.Size = 8;
    if (pool->CombineAreas(&a, &b) != &a || g_n != 3 || g_args[0] != &a || g_args[1] != &b || g_args[2] != &a) ok = 0;
    if (a.Size != 182 || a.Status != 'N' || a.NextContiguous != &c || c.PrevContiguous != &a) ok = 0;
    if (pool->CombineAreas(&a, &c) != &a || a.NextContiguous != 0 || a.Size != 222) ok = 0;     // no successor
    std::printf(ok ? "00c27f80_TEST PASS\n" : "00c27f80_TEST FAIL\n");
    return ok ? 0 : 1;
}
