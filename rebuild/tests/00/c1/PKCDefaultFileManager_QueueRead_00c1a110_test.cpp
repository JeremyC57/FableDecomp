// Behaviour test of 0x00C1A110, run on the object of the unit: under the lock: unknown file false; else the request (handle, key, offset, size, buffer, context, callback) goes into the queue and the file counts one more; a full queue takes the count back.
#define ROW "00c1a110"
#define PASS "00c1a110_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static unsigned long Pick(int n, bool known) { Node* o[64]; Walk(g_map.Root, 0, o, 0); unsigned long k = known ? o[Random(n)]->Key : NewKey(); return k; } static Node* At(unsigned long key) { Node* n = g_map.Root; while (n != g_nil && n->Key != key) n = key < n->Key ? n->Left : n->Right; return n; }
static void Test()
{
    for (int run = 0; run < 300; ++run) {
        int n = run % 20; bool known = n && run % 3; bool full = run % 5 == 2; Tree(n); Queue& q = g_m.m_requests.m_queue; q.m_writeIndex = run % 4; q.m_used = full ? 4 : run % 4; unsigned long used = q.m_used; unsigned long key = Pick(n, known); Node* f = At(key); unsigned long refs = known ? f->Value->m_refCount = 1 + Random(5) : 0;
        bool ok = Dirty(&g_m)->QueueRead(key, 0x1111, (void*)0x2222, (void*)0x3333, (void*)0x4444, (void*)0x5555); CHECK(ok == (known && !full)); CHECK(!g_locks && !g_hooks);
        if (!known) { ORDER("LU"); CHECK(q.m_used == used); continue; }
        if (full) { ORDER("LULULU"); CHECK(f->Value->m_refCount == refs && q.m_used == 4); continue; }
        ORDER("LULRU"); SFileRequest& r = g_slots[run % 4]; CHECK(f->Value->m_refCount == refs + 1 && q.m_used == used + 1 && q.m_writeIndex == (unsigned long)(run + 1) % 4 && g_lastSemaphore == &g_m.m_requests.m_mailbox.m_available);
        CHECK(r.m_hFile == f->Value->m_hFile && r.m_key == key && r.m_offset == 0x1111 && r.m_size == 0x2222 && r.m_pBuffer == (void*)0x3333 && r.m_context == (void*)0x4444 && r.m_pCallback == (IUserCallback*)0x5555);
    }
    unsigned long key; SWEEP((Tree(5), key = Pick(5, true)), Dirty(&g_m)->QueueRead(key, 1, 0, 0, 0, 0), !g_locks, 3); LATE((Tree(5), key = Pick(5, true)), Dirty(&g_m)->QueueRead(key, 1, 0, 0, 0, 0), !g_locks, 2);
    SWEEP((Tree(5), key = Pick(5, true), g_m.m_requests.m_queue.m_used = 4), Dirty(&g_m)->QueueRead(key, 1, 0, 0, 0, 0), !g_locks, 3);
}
