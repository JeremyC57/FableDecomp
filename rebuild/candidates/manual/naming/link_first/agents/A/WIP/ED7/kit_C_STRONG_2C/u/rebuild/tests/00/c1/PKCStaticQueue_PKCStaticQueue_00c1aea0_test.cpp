// Behaviour test of 0x00C1AEA0, run on the object of the unit: frees the slots; the object keeps the table of the queue.
#define ROW "00c1aea0"
#define PASS "00c1aea0_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
extern "C" void* g_queueTable[4];      // class table 0x012B2FC8
#pragma comment(linker, "/alternatename:_g_queueTable=??_7?$PKCStaticQueue@USFileRequest@@@@6B@")
static void Test()
{
    Clear(); g_watch = true; Queue& q = g_m.m_requests.m_queue; q.m_pSlots = (SFileRequest*)g_block[9]; *(void**)&q = 0; Quiet(); Dirty(EndQueue)(&q); ORDER("d"); CHECK(g_deleted == g_block[9] && *(void**)&q == g_queueTable); q.m_pSlots = 0; Dirty(EndQueue)(&q); CHECK(g_deleted == 0);
}
