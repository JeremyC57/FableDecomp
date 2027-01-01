// Behaviour test of 0x00C1AC30, run on the object of the unit: runs the reading loop of the manager it gets and returns 0.
#define ROW "00c1ac30"
#define PASS "00c1ac30_TEST PASS"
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
    Win(); g_case = 0; Tree(5); Post(3); Quiet(); CHECK(Dirty(PKCDefaultFileManager::ThreadProc)(&g_m) == 0); ORDER("WLUpryLUWLUR"); CHECK(g_answers == 1 && g_lastSemaphore == &g_m.m_done);
}
