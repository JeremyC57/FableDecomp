// Behaviour test of 0x00C1AFB0, run on the object of the unit: returns the count.
#define ROW "00c1afb0"
#define PASS "PASS_00c1afb0"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    Clear(); g_m.m_requests.m_queue.m_used = 0x80000003; CHECK(Dirty(&g_m.m_requests.m_queue)->Queue::GetCount() == 0x80000003); g_m.m_requests.m_queue.m_used = 0; CHECK(Dirty(&g_m.m_requests.m_queue)->Queue::GetCount() == 0); CHECK(g_m.m_requests.m_queue.m_capacity == 4);
}
