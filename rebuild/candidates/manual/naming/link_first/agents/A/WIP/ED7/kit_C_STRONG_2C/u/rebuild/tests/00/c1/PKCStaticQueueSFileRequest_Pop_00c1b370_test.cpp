// Behaviour test of 0x00C1B370, run on the object of the unit: takes the oldest item out and returns it; an empty queue traces line 67 and breaks.
#define ROW "00c1b370"
#define PASS "00c1b370_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static SFileRequest Make(unsigned long i) { SFileRequest r = { (void*)(i + 1), i + 2, i + 3, i + 4, (void*)(i + 5), (void*)(i + 6), (IUserCallback*)(i + 7) }; return r; } static bool Is(const SFileRequest& r, unsigned long i) { SFileRequest w = Make(i); return !memcmp(&r, &w, sizeof w); }
#define QSAID(line, text) (strcmp(g_line, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCStaticQueue.h(" #line ") : " text "\n") == 0)
static void Test()
{
    for (unsigned long cap = 1; cap < 8; ++cap) for (unsigned long at = 0; at < cap; ++at) for (unsigned long used = 1; used <= cap; ++used) {
        Clear(); Ring(cap); for (unsigned long i = 0; i < 8; ++i) g_slots[i] = Make(i * 100); Queue& q = g_m.m_requests.m_queue; q.m_writeIndex = at; q.m_used = used; SFileRequest r = Dirty(&q)->Queue::Pop(); CHECK(Is(r, (at + cap - used) % cap * 100)); CHECK(q.m_used == used - 1 && q.m_writeIndex == at && !g_hooks && !g_breaks); ORDER("");
    }
    Clear(); g_slots[2] = Make(5); g_m.m_requests.m_queue.m_writeIndex = 2; SFileRequest r = Dirty(&g_m.m_requests.m_queue)->Queue::Pop(); ORDER("HB"); CHECK(Is(r, 5) && g_m.m_requests.m_queue.m_used == 0xffffffff && QSAID(67, "Nothing in this queue - you should have checked first!"));
    Clear(); g_pfnAssertHook = 0; Dirty(&g_m.m_requests.m_queue)->Queue::Pop(); ORDER("B"); SWEEP(Clear(), Dirty(&g_m.m_requests.m_queue)->Queue::Pop(), !g_texts && g_m.m_requests.m_queue.m_used == 0, 8); LATE(Clear(), Dirty(&g_m.m_requests.m_queue)->Queue::Pop(), !g_texts, 1);
}
