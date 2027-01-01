// Behaviour test of 0x00C1B460, run on the object of the unit: index of the oldest item: write index minus count, one capacity more when that is negative.
#define ROW "00c1b460"
#define PASS "HHQNEXTPT_OK"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    for (unsigned long cap = 1; cap < 9; ++cap) for (unsigned long at = 0; at < cap; ++at) for (unsigned long used = 0; used <= cap; ++used) { Clear(); Queue& q = g_m.m_requests.m_queue; q.m_capacity = cap; q.m_writeIndex = at; q.m_used = used; int i = Dirty(&q)->Queue::OldestIndex(); CHECK(i == (used <= at ? (int)(at - used) : (int)(at + cap - used)) && q.m_used == used && q.m_writeIndex == at); }
}
