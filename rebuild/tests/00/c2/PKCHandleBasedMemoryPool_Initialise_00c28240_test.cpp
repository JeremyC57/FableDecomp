// Behaviour test for 0x00C28240: the old buffer goes, a new one is aligned to 16 and becomes one free area; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_Initialise_00c28240.cpp"

static CHeader* g_args[8]; static int g_n = 0;
void PKCHandleBasedMemoryPool::InsertFreeArea_00c27ef0(CHeader* area) { g_args[g_n++] = area; }
static void* g_at; static unsigned long g_bytes; static CHeader g_made;
CHeader* PKCHandleBasedMemoryPool::CreateArea(void* address, unsigned long size, CHeader* prev, CHeader* next)
{
    g_at = address; g_bytes = size; g_made.PrevContiguous = prev; g_made.NextContiguous = next;
    return &g_made;
}
static int g_released = 0; static unsigned long g_asked = 0; static char g_block[256];
void PKCHandleBasedMemoryPool::ReleaseBuffer() { ++g_released; }
void* __fastcall PoolAlloc(unsigned long size) { g_asked = size; return g_block + 3; }
int main()
{
    int ok = 1;
    PKCHandleBasedMemoryPool* pool = (PKCHandleBasedMemoryPool*)std::calloc(1, sizeof(PKCHandleBasedMemoryPool));   // no constructor: the members are set by hand
    pool->Initialise(200, 16);
    unsigned long at = (unsigned long)pool->Buffer;
    if (g_released != 1 || g_asked != 216 || pool->PoolSize != 200 || pool->MaxBlocksToTryOnPartialDefrag != 16 || pool->UnalignedBuffer != g_block + 3) ok = 0;
    if (at % 16 != 0 || at < (unsigned long)(g_block + 3) || at > (unsigned long)(g_block + 18)) ok = 0;
    if (g_at != pool->Buffer || g_bytes != 200 || g_made.PrevContiguous || g_made.NextContiguous || g_n != 1 || g_args[0] != &g_made) ok = 0;
    std::printf(ok ? "00c28240_TEST PASS\n" : "00c28240_TEST FAIL\n");
    return ok ? 0 : 1;
}
