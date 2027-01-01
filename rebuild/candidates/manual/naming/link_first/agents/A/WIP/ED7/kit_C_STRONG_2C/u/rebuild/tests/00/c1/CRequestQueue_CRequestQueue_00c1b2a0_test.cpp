// Behaviour test of 0x00C1B2A0, run on the object of the unit: destroys the mailbox (semaphore, lock), then the queue with its slots.
#define ROW "00c1b2a0"
#define PASS "00c1b2a0_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    Clear(); g_watch = true; CRequestQueue* q = &g_m.m_requests; q->m_queue.m_pSlots = (SFileRequest*)g_block[9]; Quiet(); g_sections = g_semaphores = g_blocks = 1; Dirty(EndQueues)(q); ORDER("scd"); CHECK(g_deleted == g_block[9] && g_lastSemaphore == &q->m_mailbox.m_available && g_lastSection == &q->m_mailbox.m_lock);
    LATE((Clear(), q->m_queue.m_pSlots = (SFileRequest*)g_block[9], g_sections = g_semaphores = g_blocks = 1), Dirty(EndQueues)(q), !g_sections && !g_semaphores && !g_blocks, 2);
}
