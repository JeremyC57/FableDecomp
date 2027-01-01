// Behaviour test of 0x00C1B030, run on the object of the unit: waits for the semaphore, then takes an item under the lock; an empty queue at that point traces line 63 and breaks.
#define ROW "00c1b030"
#define PASS "00c1b030_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static SFileRequest Make(unsigned long i) { SFileRequest r = { (void*)(i + 1), i + 2, i + 3, i + 4, (void*)(i + 5), (void*)(i + 6), (IUserCallback*)(i + 7) }; return r; } static bool Is(const SFileRequest& r, unsigned long i) { SFileRequest w = Make(i); return !memcmp(&r, &w, sizeof w); }
#define QSAID(line, text) (strcmp(g_line, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCStaticQueue.h(" #line ") : " text "\n") == 0)
struct Other : PKCQueue<SFileRequest> { unsigned long count; long full; const SFileRequest* pushed; virtual SFileRequest Pop() { CHECK(g_locks == 1); Step('o'); Fuse(); return Make(40); } virtual long Push(const SFileRequest* r) { CHECK(g_locks == 1); pushed = r; Step('i'); Fuse(); return 1; } virtual unsigned long GetCount() { CHECK(g_locks == 1); Step('#'); return count; } virtual long IsFull() { CHECK(g_locks == 1); Step('?'); Fuse(); return full; } }; static Other g_queue;
static void Test()
{
    Clear(); Mailbox* m = &g_m.m_requests.m_mailbox; m->m_pQueue = &g_queue; g_queue.count = 1; SFileRequest r = Dirty(m)->Receive(); ORDER("WL#oU"); CHECK(Is(r, 40) && g_lastSemaphore == &m->m_available && g_lastLock == &m->m_lock && !g_hooks); g_queue.count = 0x80000000; Dirty(m)->Receive(); ORDER("WL#oU");
    g_queue.count = 0; r = Dirty(m)->Receive(); ORDER("WL#HBoU"); CHECK(Is(r, 40) && !strcmp(g_line, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCMailbox.h(63) : the queue is out of step with the mailbox handler\n")); g_pfnAssertHook = 0; Dirty(m)->Receive(); ORDER("WL#BoU"); g_pfnAssertHook = Sink;
    SWEEP((g_breaks = 0, Quiet()), Dirty(m)->Receive(), !g_locks && !g_texts, 11); LATE((g_breaks = 0, Quiet()), Dirty(m)->Receive(), !g_locks && !g_texts, 2);
}
