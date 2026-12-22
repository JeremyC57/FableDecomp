// Behaviour test for the unwind funclet 0x012134E3, through its parent 0x00C28AE0: the members are zeroed, the lists cleared, the default handler installed and the defaults set; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_PKCHandleBasedMemoryPool_00c28ae0.cpp"

static char g_nil[4]; char* _afxPchNil = g_nil; static int g_clears = 0;
void __cdecl operator delete(void*) throw() { }
static int g_nameDtors = 0; CString::~CString() { ++g_nameDtors; }
void PKCHandleBasedMemoryPool::ClearFreeLists() throw() { ++g_clears; if (FailureHandler != 0) g_clears = 100; for (int i = 0; i < 256; ++i) FreeLists[i] = 0; }
inline void* operator new(size_t, void* p, int) { return p; }
int PKCFailedAllocationHandler::HandleFailedAllocation(long) { return 0; }
void PKCHandleBasedMemoryPool::MoveResource(void*, long, void*, void*, unsigned long) { }
int PKCHandleBasedMemoryPool::CanMoveResource(void*, long) { return 1; }
void PKCHandleBasedMemoryPool::ValidateResource(void*) { }
void std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Xlen() const { std::abort(); }
int main()
{
    int ok = 1;
    PKCHandleBasedMemoryPool* pool = (PKCHandleBasedMemoryPool*)std::calloc(1, sizeof(PKCHandleBasedMemoryPool));   // no constructor: the members are set by hand
    std::memset(pool, 0xcd, sizeof *pool);
    if (new (pool, 0) PKCHandleBasedMemoryPool != pool || sizeof *pool != 0x454) ok = 0;
    if (pool->Buffer || pool->UnalignedBuffer || pool->PoolSize || pool->AllocatedSize || pool->NumAllocations || pool->LockCount) ok = 0;
    if (pool->LargestFreeArea != (long)0xcdcdcdcd || pool->MaxBlocksToTryOnPartialDefrag != (long)0xcdcdcdcd) ok = 0;     // not set here
    if (g_clears != 1 || pool->FailureHandler != &pool->DefaultFailureHandler || (char*)&pool->DefaultFailureHandler - (char*)pool != 0x34) ok = 0;
    if (pool->MaxFreeSizeBeforeDefrag != 0x80000 || pool->MaxFreeSizeBeforeFailure != 0x100000 || pool->m_28 != 1 || pool->m_2c != 0x10) ok = 0;
    if (pool->Handles._Myfirst || pool->Handles._Mylast || pool->Handles._Myend || pool->FirstUnusedHandle != -1) ok = 0;
    if (pool->FreeLists[0] || pool->FreeLists[255] || g_nameDtors != 0) ok = 0;
    if (*(char**)&pool->Name != g_nil || pool->DefaultFailureHandler.HandleFailedAllocation(5) != 0) ok = 0;
    std::printf(ok ? "012134e3_TEST PASS\n" : "012134e3_TEST FAIL\n");
    return ok ? 0 : 1;
}
