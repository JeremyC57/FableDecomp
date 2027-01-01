// Behaviour test of 0x00C1B330, run on the object of the unit: slot 1 of the table: one node of 0x18 bytes from the heap, 0 without memory.
#define ROW "00c1b330"
#define PASS "00c1b330_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    typedef void* (__fastcall* Allocate_)(void* self); Clear(); g_watch = true; CHECK(Dirty((Allocate_)g_heapTable[1])(&g_m.m_allocator) == g_block[0] && g_size == 0x18 && g_size == sizeof(Node)); ORDER("n"); g_none = true; CHECK(Dirty((Allocate_)g_heapTable[1])(&g_m.m_allocator) == 0);
}
