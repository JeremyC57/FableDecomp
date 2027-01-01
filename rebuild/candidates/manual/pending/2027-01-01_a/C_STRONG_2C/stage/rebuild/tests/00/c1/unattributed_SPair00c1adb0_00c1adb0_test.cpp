// Behaviour test of 0x00C1ADB0, run on the object of the unit: destroys the semaphore, then the lock.
#define ROW "00c1adb0"
#define PASS "00c1adb0_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    Clear(); g_sections = g_semaphores = 1; Mailbox* m = &g_m.m_requests.m_mailbox; Dirty(EndMailbox)(m); ORDER("sc"); CHECK(g_lastSemaphore == &m->m_available && g_lastSection == &m->m_lock);
    LATE((Clear(), g_sections = g_semaphores = 1), Dirty(EndMailbox)(m), !g_sections && !g_semaphores, 2);
}
