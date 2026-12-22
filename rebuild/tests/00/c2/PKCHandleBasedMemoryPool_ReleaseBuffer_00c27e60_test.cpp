// Behaviour test for 0x00C27E60: the buffer is freed once and its words cleared, the statistics are cleared always; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_ReleaseBuffer_00c27e60.cpp"

static void* g_freed = 0; static int g_calls = 0;
void __fastcall PoolFree(void* block) { g_freed = block; ++g_calls; }
int main()
{
    int ok = 1;
    PKCHandleBasedMemoryPool* pool = (PKCHandleBasedMemoryPool*)std::calloc(1, sizeof(PKCHandleBasedMemoryPool));   // no constructor: the members are set by hand
    char block[8];
    pool->UnalignedBuffer = block; pool->Buffer = block + 4; pool->PoolSize = 100;
    pool->AllocatedSize = 1; pool->NumAllocations = 2; pool->LockCount = 3; pool->LargestFreeArea = 4;
    pool->ReleaseBuffer();
    if (g_calls != 1 || g_freed != block || pool->UnalignedBuffer || pool->Buffer || pool->PoolSize) ok = 0;
    if (pool->AllocatedSize || pool->NumAllocations || pool->LockCount || pool->LargestFreeArea) ok = 0;
    char other[4]; pool->Buffer = other; pool->PoolSize = 77; pool->LockCount = 5; pool->NumAllocations = 3; pool->MaxFreeSizeBeforeDefrag = 7;
    pool->ReleaseBuffer();                                  // no unaligned buffer: nothing to free, buffer and size stay, the counts are cleared, the word behind them is not touched
    if (g_calls != 1 || pool->Buffer != other || pool->PoolSize != 77 || pool->LockCount != 0 || pool->NumAllocations != 0 || pool->MaxFreeSizeBeforeDefrag != 7) ok = 0;
    std::printf(ok ? "00c27e60_TEST PASS\n" : "00c27e60_TEST FAIL\n");
    return ok ? 0 : 1;
}
