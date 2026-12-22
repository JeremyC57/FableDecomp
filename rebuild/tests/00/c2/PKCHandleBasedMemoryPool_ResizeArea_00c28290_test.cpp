// Behaviour test for 0x00C28290: spare bytes become a free area when they hold more than a header, else padding; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_ResizeArea_00c28290.cpp"

static CHeader* g_args[8]; static int g_n = 0;
void PKCHandleBasedMemoryPool::InsertFreeArea_00c27ef0(CHeader* area) { g_args[g_n++] = area; }
static void* g_at; static unsigned long g_bytes; static CHeader g_made;
CHeader* PKCHandleBasedMemoryPool::CreateArea(void* address, unsigned long size, CHeader* prev, CHeader* next)
{
    g_at = address; g_bytes = size; g_made.PrevContiguous = prev; g_made.NextContiguous = next;
    return &g_made;
}
int main()
{
    int ok = 1;
    PKCHandleBasedMemoryPool* pool = (PKCHandleBasedMemoryPool*)std::calloc(1, sizeof(PKCHandleBasedMemoryPool));   // no constructor: the members are set by hand
    CHeader a, next; std::memset(&a, 0, sizeof a); a.Size = 200; a.NextContiguous = &next;
    pool->ResizeArea(&a, 100);
    if (a.Size != 100 || a.Padding != 0 || g_at != (char*)&a + 132 || g_bytes != 100 || g_made.PrevContiguous != &a || g_made.NextContiguous != &next || g_n != 1 || g_args[0] != &g_made) ok = 0;
    pool->ResizeArea(&a, 68);                               // 32 spare bytes: exactly a header, too few
    if (a.Size != 68 || a.Padding != 32 || g_n != 1) ok = 0;
    a.Size = 256;
    pool->ResizeArea(&a, 240);                              // 16 spare bytes
    if (a.Size != 240 || a.Padding != 16 || g_n != 1) ok = 0;
    std::printf(ok ? "00c28290_TEST PASS\n" : "00c28290_TEST FAIL\n");
    return ok ? 0 : 1;
}
