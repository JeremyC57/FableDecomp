// Behaviour test of 0x00C1B6D0, run on the object of the unit: makes the queue, then the mailbox on it with the same capacity.
#define ROW "00c1b6d0"
#define PASS "00c1b6d0_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
extern "C" void* __fastcall MakeQueuesR(void* self, int, long capacity);
#pragma comment(linker, "/alternatename:@MakeQueuesR@12=??0CRequestQueue@@QAE@J@Z")
static void Test()
{
    Clear(); g_watch = true; CRequestQueue* q = &g_m.m_requests; memset((void*)q, 0x33, sizeof *q); g_nextBlock = 0; Quiet(); CHECK(Dirty(MakeQueuesR)(q, 0, 3) == q); ORDER("nCS"); CHECK(g_size == 3 * 0x1c && q->m_queue.m_capacity == 3 && q->m_queue.m_pSlots == (SFileRequest*)g_block[0] && !q->m_queue.m_used && !q->m_queue.m_writeIndex && q->m_mailbox.m_pQueue == &q->m_queue && g_maximum == 3 && !g_initial && g_lastSection == &q->m_mailbox.m_lock && g_lastSemaphore == &q->m_mailbox.m_available);
    SWEEP((Quiet(), g_nextBlock = 0), Dirty(MakeQueuesR)(q, 0, 3), !g_sections && !g_semaphores && !g_blocks, 3);
}
