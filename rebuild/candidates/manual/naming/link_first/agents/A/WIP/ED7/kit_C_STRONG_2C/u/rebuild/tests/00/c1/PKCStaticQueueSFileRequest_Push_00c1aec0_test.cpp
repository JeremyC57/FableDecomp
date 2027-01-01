// Behaviour test of 0x00C1AEC0, run on the object of the unit: copies the item into the next slot, goes round at the end and returns the new count; a full queue traces line 57 and breaks, and writes all the same.
#define ROW "00c1aec0"
#define PASS "00c1aec0_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static SFileRequest Make(unsigned long i) { SFileRequest r = { (void*)(i + 1), i + 2, i + 3, i + 4, (void*)(i + 5), (void*)(i + 6), (IUserCallback*)(i + 7) }; return r; } static bool Is(const SFileRequest& r, unsigned long i) { SFileRequest w = Make(i); return !memcmp(&r, &w, sizeof w); }
#define QSAID(line, text) (strcmp(g_line, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCStaticQueue.h(" #line ") : " text "\n") == 0)
static void Test()
{
    for (unsigned long cap = 1; cap < 8; ++cap) for (unsigned long at = 0; at < cap; ++at) for (unsigned long used = 0; used <= cap; ++used) {
        Clear(); Ring(cap); Queue& q = g_m.m_requests.m_queue; q.m_writeIndex = at; q.m_used = used; SFileRequest r = Make(at * 100); CHECK(Dirty(&q)->Queue::Push(&r) == (long)used + 1); CHECK(q.m_used == used + 1 && q.m_writeIndex == (at + 1) % cap && q.m_capacity == cap && q.m_pSlots == g_slots);
        for (unsigned long i = 0; i < 8; ++i) CHECK(i == at ? Is(g_slots[i], at * 100) : g_slots[i].m_key == 0x11111111); bool full = used == cap; CHECK(g_hooks == full && g_breaks == full); ORDER(full ? "HB" : ""); if (full) CHECK(QSAID(57, "This queue is full!"));
    }
    SFileRequest r = Make(0); Clear(); g_m.m_requests.m_queue.m_used = 4; g_pfnAssertHook = 0; Dirty(&g_m.m_requests.m_queue)->Queue::Push(&r); ORDER("B"); SWEEP((Clear(), g_m.m_requests.m_queue.m_used = 4), Dirty(&g_m.m_requests.m_queue)->Queue::Push(&r), !g_texts && g_m.m_requests.m_queue.m_used == 4, 8); LATE((Clear(), g_m.m_requests.m_queue.m_used = 4), Dirty(&g_m.m_requests.m_queue)->Queue::Push(&r), !g_texts, 1);
}
