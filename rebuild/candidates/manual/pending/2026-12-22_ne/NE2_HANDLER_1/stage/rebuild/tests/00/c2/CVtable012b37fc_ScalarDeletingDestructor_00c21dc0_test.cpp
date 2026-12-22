// Behaviour test for 0x00C21DC0: the deleting destructor leaves the class's table behind and frees the object only when bit 0 is set; the row's own source is compiled in.
#include <cstdio>
#include <cstring>
#include "../src/compiled/00/c2/CVtable012b37fc_ScalarDeletingDestructor_00c21dc0.cpp"

static long g_size = 0; static int g_freed = 0;
int PKCFailedAllocationHandler::HandleFailedAllocation(long size) { g_size = size; return 0; }
int CPanelFailedAllocationHandler::HandleFailedAllocation(long) { return (int)m_key; }
void __cdecl operator delete(void*) throw() { ++g_freed; }
inline void* operator new(size_t, void* p, int) { return p; }
int main()
{
    int ok = 1; unsigned char raw[8]; std::memset(raw, 0x3c, sizeof raw);
    PKCFailedAllocationHandler* p = new (raw, 0) PKCFailedAllocationHandler;
    void* table = *(void**)raw;
    if (sizeof(PKCFailedAllocationHandler) != 4 || p->HandleFailedAllocation(9) != 0 || g_size != 9) ok = 0;
    p->~PKCFailedAllocationHandler();                        // through the table, flag 0
    if (*(void**)raw != table || g_freed != 0) ok = 0;
    delete p;                                                // flag 1
    if (*(void**)raw != table || raw[4] != 0x3c || g_freed != 1) ok = 0;
    std::printf(ok ? "00c21dc0_TEST PASS\n" : "00c21dc0_TEST FAIL\n");
    return ok ? 0 : 1;
}
