// Behaviour test for 0x00C282E0: a freed area is merged with its free neighbours, first the next, then the previous one; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c2/CLandscapeFreeAreaList00c282e0_MergeFreeArea_00c282e0.cpp"

static CHeader* g_first[4]; static CHeader* g_second[4]; static int g_n = 0;
CHeader* PKCHandleBasedMemoryPool::CombineAreas(CHeader* first, CHeader* second) { g_first[g_n] = first; g_second[g_n++] = second; return first; }
int main()
{
    int ok = 1;
    PKCHandleBasedMemoryPool* pool = (PKCHandleBasedMemoryPool*)std::calloc(1, sizeof(PKCHandleBasedMemoryPool));   // no constructor: the members are set by hand
    CHeader a, b, c; std::memset(&a, 0, sizeof a); b = c = a;
    b.PrevContiguous = &a; b.NextContiguous = &c; a.Status = 'N'; c.Status = 'N';
    if (pool->CombineAdjacentAreas(&b) != &a || g_n != 2 || g_first[0] != &b || g_second[0] != &c || g_first[1] != &a || g_second[1] != &b) ok = 0;
    a.Status = 'T'; g_n = 0;
    if (pool->CombineAdjacentAreas(&b) != &b || g_n != 1 || g_first[0] != &b || g_second[0] != &c) ok = 0;
    c.Status = 'T'; g_n = 0;
    if (pool->CombineAdjacentAreas(&b) != &b || g_n != 0) ok = 0;
    b.PrevContiguous = 0; b.NextContiguous = 0;
    if (pool->CombineAdjacentAreas(&b) != &b || g_n != 0) ok = 0;
    std::printf(ok ? "00c282e0_TEST PASS\n" : "00c282e0_TEST FAIL\n");
    return ok ? 0 : 1;
}
