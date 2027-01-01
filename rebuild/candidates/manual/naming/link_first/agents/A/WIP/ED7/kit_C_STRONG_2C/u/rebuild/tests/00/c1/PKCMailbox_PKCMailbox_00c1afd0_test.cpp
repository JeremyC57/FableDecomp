// Behaviour test of 0x00C1AFD0, run on the object of the unit: a lock, the queue it gets and a semaphore (0, capacity).
#define ROW "00c1afd0"
#define PASS "00c1afd0_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
extern "C" void* __fastcall MakeMailboxR(void* self, int, void* queue, long capacity);
#pragma comment(linker, "/alternatename:@MakeMailboxR@16=??0?$PKCMailbox@USFileRequest@@@@QAE@PAV?$PKCQueue@USFileRequest@@@@J@Z")
static void Test()
{
    Mailbox* m = &g_m.m_requests.m_mailbox; Clear(); m->m_pQueue = 0; CHECK(Dirty(MakeMailboxR)(m, 0, (void*)0x1230, 17) == m); ORDER("CS"); CHECK(m->m_pQueue == (void*)0x1230 && g_initial == 0 && g_maximum == 17 && g_lastSection == &m->m_lock && g_lastSemaphore == &m->m_available);
    SWEEP(Quiet(), Dirty(MakeMailboxR)(m, 0, 0, 1), !g_sections && !g_semaphores, 2);
}
