// Behaviour test of 0x00C1B320, run on the object of the unit: slot 0 of the table: gives the node back to the heap.
#define ROW "00c1b320"
#define PASS "00c1b320_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    typedef void (__fastcall* Free_)(void* self, int, void* node); Clear(); g_watch = true; Dirty((Free_)g_heapTable[0])(&g_m.m_allocator, 0, &g_node[4]); ORDER("d"); CHECK(g_deleted == &g_node[4]); Dirty((Free_)g_heapTable[0])(&g_m.m_allocator, 0, 0); CHECK(g_deleted == 0);
}
