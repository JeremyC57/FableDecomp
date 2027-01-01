// Behaviour test of 0x00C1AFC0, run on the object of the unit: 1 when the count has reached the capacity, unsigned, else 0.
#define ROW "00c1afc0"
#define PASS "PASS_00c1afc0"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    static const unsigned long v[] = { 0, 1, 3, 4, 5, 0x7fffffff, 0x80000000, 0xffffffff }; for (int i = 0; i < 8; ++i) for (int j = 0; j < 8; ++j) { Clear(); g_m.m_requests.m_queue.m_used = v[i]; g_m.m_requests.m_queue.m_capacity = v[j]; CHECK(Dirty(&g_m.m_requests.m_queue)->Queue::IsFull() == (long)(i >= j)); }
}
