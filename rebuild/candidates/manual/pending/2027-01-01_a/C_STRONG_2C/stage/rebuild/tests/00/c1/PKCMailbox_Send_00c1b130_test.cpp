// Behaviour test of 0x00C1B130, run on the object of the unit: under the lock: a full queue 1; else the semaphore counts on, then the item goes in, 0.
#define ROW "00c1b130"
#define PASS "00c1b130_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static SFileRequest Make(unsigned long i) { SFileRequest r = { (void*)(i + 1), i + 2, i + 3, i + 4, (void*)(i + 5), (void*)(i + 6), (IUserCallback*)(i + 7) }; return r; } static bool Is(const SFileRequest& r, unsigned long i) { SFileRequest w = Make(i); return !memcmp(&r, &w, sizeof w); }
#define QSAID(line, text) (strcmp(g_line, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCStaticQueue.h(" #line ") : " text "\n") == 0)
struct Other : PKCQueue<SFileRequest> { unsigned long count; long full; const SFileRequest* pushed; virtual SFileRequest Pop() { CHECK(g_locks == 1); Step('o'); Fuse(); return Make(40); } virtual long Push(const SFileRequest* r) { CHECK(g_locks == 1); pushed = r; Step('i'); Fuse(); return 1; } virtual unsigned long GetCount() { CHECK(g_locks == 1); Step('#'); return count; } virtual long IsFull() { CHECK(g_locks == 1); Step('?'); Fuse(); return full; } }; static Other g_queue;
static void Test()
{
    Clear(); Mailbox* m = &g_m.m_requests.m_mailbox; m->m_pQueue = &g_queue; SFileRequest r = Make(3); g_queue.full = 0; CHECK(Dirty(m)->Send(&r) == 0); ORDER("L?RiU"); CHECK(g_queue.pushed == &r && g_lastSemaphore == &m->m_available && g_lastLock == &m->m_lock);
    g_queue.full = -1; CHECK(Dirty(m)->Send(&r) == 1); ORDER("L?U"); g_queue.full = 0; SWEEP(Quiet(), Dirty(m)->Send(&r), !g_locks, 4); LATE(Quiet(), Dirty(m)->Send(&r), !g_locks, 1);
}
