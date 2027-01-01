// Behaviour test of 0x00C1B340, run on the object of the unit: an empty queue with room for the capacity it gets.
#define ROW "00c1b340"
#define PASS "00c1b340_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
extern "C" void* g_queueTable[4];      // class table 0x012B2FC8
#pragma comment(linker, "/alternatename:_g_queueTable=??_7?$PKCStaticQueue@USFileRequest@@@@6B@")
extern "C" void* __fastcall MakeQueueR(void* self, int, long capacity);
#pragma comment(linker, "/alternatename:@MakeQueueR@12=??0?$PKCStaticQueue@USFileRequest@@@@QAE@J@Z")
static void Test()
{
    Clear(); g_watch = true; Queue& q = g_m.m_requests.m_queue; for (long cap = 1; cap < 5; ++cap) { memset((void*)&q, 0x33, sizeof q); g_nextBlock = 0; Quiet(); CHECK(Dirty(MakeQueueR)(&q, 0, cap) == &q); ORDER("n"); CHECK(g_size == cap * 0x1c && q.m_pSlots == (SFileRequest*)g_block[0] && q.m_capacity == (unsigned long)cap && !q.m_used && !q.m_writeIndex && *(void**)&q == g_queueTable); }
}
