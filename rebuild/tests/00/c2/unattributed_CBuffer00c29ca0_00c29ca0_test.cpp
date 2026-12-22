// Behaviour test for 0x00C29CA0: the handle table is freed once and the three pointers are zeroed; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c2/unattributed_CBuffer00c29ca0_00c29ca0.cpp"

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
    typedef std::vector<PKCHandleBasedMemoryPool::CHandleInfo> CHandles;
    int table; CHandles& h = pool->Handles; h._Myfirst = (PKCHandleBasedMemoryPool::CHandleInfo*)&table; h._Mylast = h._Myfirst; h._Myend = h._Myfirst;
    h.~CHandles();
    if (std::strcmp(g_seq, "D") != 0 || g_freed != &table || h._Myfirst || h._Mylast || h._Myend || sizeof(CHandles) != 16) ok = 0;
    h.~CHandles();                                          // empty: nothing to free
    if (std::strcmp(g_seq, "D") != 0) ok = 0;
    std::printf(ok ? "00c29ca0_TEST PASS\n" : "00c29ca0_TEST FAIL\n");
    return ok ? 0 : 1;
}
