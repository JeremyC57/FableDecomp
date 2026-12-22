// Behaviour test for 0x00C22E30: the deleting destructor runs the destructor, frees the object only when bit 0 is set; the row's own source is compiled in.
#include <cstdio>
#include <cstring>
#include "../src/compiled/00/c2/CLandscapeBackgroundPatch_vectordeletingdestructor_00c22e30.cpp"

static long g_size = 0; static int g_freed = 0;
int PKCFailedAllocationHandler::HandleFailedAllocation(long) { return 0; }
int CPanelFailedAllocationHandler::HandleFailedAllocation(long size) { g_size = size; return (int)m_key; }
void __cdecl operator delete(void*) throw() { ++g_freed; }
static int g_dummy; static CSoundEventManager* const g_manager = (CSoundEventManager*)&g_dummy;   // only its address is used
inline void* operator new(size_t, void* p, int) { return p; }
int main()
{
    int ok = 1; unsigned char raw[sizeof(CPanelFailedAllocationHandler)]; std::memset(raw, 0x3c, sizeof raw);
    CPanelFailedAllocationHandler* h = new (raw, 0) CPanelFailedAllocationHandler(g_manager, 7);
    PKCFailedAllocationHandler base; PKCFailedAllocationHandler* p = h;
    void* own = *(void**)raw; void* basetable = *(void**)&base;
    p->~PKCFailedAllocationHandler();                       // flag 0
    if (*(void**)raw != basetable || g_freed != 0) ok = 0;
    h = new (raw, 0) CPanelFailedAllocationHandler(g_manager, 7); p = h;
    if (*(void**)raw != own) ok = 0;
    delete p;                                               // flag 1
    if (*(void**)raw != basetable || g_freed != 1) ok = 0;
    std::printf(ok ? "CLandscapeBackgroundPatch_00c22e30_TEST PASS\n" : "00c22e30_TEST FAIL\n");
    return ok ? 0 : 1;
}
