// Behaviour test of 0x00C1A9C0, run on the object of the unit: takes requests until the key -1: seeks, reads, answers the callback (a refused read traces line 40, a short one line 45) and releases the file; at the end it reports itself done.
#define ROW "00c1a9c0"
#define PASS "00c1a9c0_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static SFileRequest g_want; static int g_case; static void* g_moved; static int g_answers;
static unsigned long __stdcall Seek(void* h, long distance, long* high, unsigned long method) { CHECK(h == g_want.m_hFile && (unsigned long)distance == g_want.m_offset && !high && !method); Step('p'); return 0; }
static int __stdcall Reading(void* h, void* buffer, unsigned long size, unsigned long* read, void* overlapped) { CHECK(h == g_want.m_hFile && buffer == g_want.m_pBuffer && size == g_want.m_size && !overlapped); Step('r'); *read = g_case == 2 ? size - 1 : size; return g_case != 1; }
static int __stdcall Shut(void*) { Step('h'); return 1; }
struct Answer : IUserCallback { virtual void ReplyToUser(bool success, void* context) { ++g_answers; CHECK(success == (g_case == 0) && context == g_want.m_context); Step(success ? 'y' : 'x'); } }; static Answer g_answer;
static Node* Post(unsigned long refs) { Node* f = &g_node[Random(g_nodes)]; f->Value->m_refCount = refs; SFileRequest r = { f->Value->m_hFile, f->Key, 0x80001234, 500, (void*)0x3333, (void*)0x4444, &g_answer }; g_want = r; g_slots[0] = r; SFileRequest q = { 0, 0xffffffff, 0, 0, 0, 0, 0 }; g_slots[1] = q; Queue& k = g_m.m_requests.m_queue; k.m_used = 2; k.m_writeIndex = 2; return f; }
static void Win() { Import("SetFilePointer", Seek); Import("ReadFile", Reading); Import("CloseHandle", Shut); g_watch = true; }
static void Test()
{
    Win();
    for (g_case = 0; g_case < 3; ++g_case) for (int last = 0; last < 2; ++last) {
        Tree(9); Node* f = Post(last ? 1 : 3); unsigned long key = f->Key; SOpenFile* file = f->Value; Quiet(); Dirty(&g_m)->AsyncReadThread(); CHECK(g_m.m_requests.m_queue.m_used == 0 && g_lastSemaphore == &g_m.m_done && !g_breaks && !g_locks && !g_texts);
        static const char* order[3][2] = { { "WLUpryLUWLUR", "WLUpryLdhdUWLUR" }, { "WLUprHxLUWLUR", "WLUprHxLdhdUWLUR" }, { "WLUprHxLUWLUR", "WLUprHxLdhdUWLUR" } }; ORDER(order[g_case][last]); CHECK(file->m_refCount == (unsigned long)(last ? 0 : 2)); CHECK(Has(g_map.Root, key) == !last);
        if (g_case == 1) CHECK(SAID(40, "win32 error")); if (g_case == 2) CHECK(SAID(45, "asked for 500bytes, only read 499u bytes")); CHECK(g_hooks == (g_case != 0));
    }
    CHECK(g_answers == 6); Tree(1); Post(1); g_m.m_requests.m_queue.m_used = 1; Quiet(); Dirty(&g_m)->AsyncReadThread(); ORDER("WLUR"); CHECK(g_answers == 6);
    for (g_case = 1; g_case < 3; ++g_case) { SWEEP((Tree(4), Post(3)), Dirty(&g_m)->AsyncReadThread(), !g_locks && !g_texts, 9); LATE((Tree(4), Post(3)), Dirty(&g_m)->AsyncReadThread(), !g_locks && !g_texts, 3); }
}
