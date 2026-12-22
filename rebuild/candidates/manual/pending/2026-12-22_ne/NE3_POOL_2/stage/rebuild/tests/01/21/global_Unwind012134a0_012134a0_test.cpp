// Behaviour test for the unwind funclet 0x012134A0, through its parent 0x00C287E0: the buffer is released first, then the name, the handle table and the failure handler; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c2/unattributed_CStackOwner00c287e0dtor_00c287e0.cpp"

static char g_seq[16]; static void* g_freed = 0;
static void Note(char c) { size_t n = std::strlen(g_seq); if (n < 15) g_seq[n] = c; }
void __cdecl operator delete(void* block) throw() { Note('D'); g_freed = block; }
CString::~CString() { Note('S'); }
void PKCHandleBasedMemoryPool::ReleaseBuffer() { Note('R'); }
int PKCFailedAllocationHandler::HandleFailedAllocation(long) { return 0; }
void PKCHandleBasedMemoryPool::MoveResource(void*, long, void*, void*, unsigned long) { }
int PKCHandleBasedMemoryPool::CanMoveResource(void*, long) { return 1; }
void PKCHandleBasedMemoryPool::ValidateResource(void*) { }
int main()
{
    int ok = 1;
    PKCHandleBasedMemoryPool* pool = (PKCHandleBasedMemoryPool*)std::calloc(1, sizeof(PKCHandleBasedMemoryPool));   // no constructor: the members are set by hand
    PKCFailedAllocationHandler handler; void* handlerTable = *(void**)&handler;
    int table; pool->Handles._Myfirst = (PKCHandleBasedMemoryPool::CHandleInfo*)&table; pool->Handles._Mylast = pool->Handles._Myfirst; pool->Handles._Myend = pool->Handles._Myfirst;
    pool->PoolSize = 9;
    pool->~PKCHandleBasedMemoryPool();
    if (std::strcmp(g_seq, "RSD") != 0 || g_freed != &table || pool->Handles._Myfirst || pool->Handles._Mylast || pool->Handles._Myend) ok = 0;
    if (*(void**)&pool->DefaultFailureHandler != handlerTable || *(void**)pool == 0 || pool->PoolSize != 9) ok = 0;
    g_seq[0] = g_seq[1] = g_seq[2] = 0;
    pool->~PKCHandleBasedMemoryPool();                      // no table: nothing to free
    if (std::strcmp(g_seq, "RS") != 0) ok = 0;
    std::printf(ok ? "012134a0_TEST PASS\n" : "012134a0_TEST FAIL\n");
    return ok ? 0 : 1;
}
