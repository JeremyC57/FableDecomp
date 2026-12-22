// Behaviour test for 0x00C22060: the constructor keeps both arguments in order and installs the class's own table (slot 1 is its own override); the row's own source is compiled in.
#include <cstdio>
#include <cstring>
#include "../src/compiled/00/c2/CVtable012b3850_CVtable012b3850_00c22060.cpp"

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
    if (sizeof *h != 0x0c || *(void**)(raw + 4) != g_manager || *(long*)(raw + 8) != 7) ok = 0;
    if (own == basetable || p->HandleFailedAllocation(64) != 7 || g_size != 64) ok = 0;
    std::printf(ok ? "00c22060_TEST PASS\n" : "00c22060_TEST FAIL\n");
    return ok ? 0 : 1;
}
