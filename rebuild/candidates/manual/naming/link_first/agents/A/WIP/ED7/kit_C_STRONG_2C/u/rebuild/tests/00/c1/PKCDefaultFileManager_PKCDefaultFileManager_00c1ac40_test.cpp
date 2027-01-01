// Behaviour test of 0x00C1AC40, run on the object of the unit: makes the lock, the map on its own allocator, a queue of 40 requests with its mailbox and the semaphore (0, 1), starts the reading thread and waits 20 ms; no thread: line 234 and break.
#define ROW "00c1ac40"
#define PASS "00c1ac40_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
extern "C" void* g_managerTable[2];      // class table 0x012B30E4
#pragma comment(linker, "/alternatename:_g_managerTable=??_7PKCDefaultFileManager@@6B@")
extern "C" void* g_queueTable[4];      // class table 0x012B2FC8
#pragma comment(linker, "/alternatename:_g_queueTable=??_7?$PKCStaticQueue@USFileRequest@@@@6B@")
static void* g_manager; static void* g_thread; static void* __stdcall Start(void* sec, unsigned long stack, unsigned long (__stdcall* run)(void*), void* arg, unsigned long flags, unsigned long* id) { CHECK(!sec && stack == 0x3000 && run == PKCDefaultFileManager::ThreadProc && arg == g_manager && !flags && !id); CHECK(g_semaphores == 2 && ((PKCDefaultFileManager*)arg)->m_nextKey == 0); Step('t'); return g_thread; } static void __stdcall Nap(unsigned long ms) { CHECK(ms == 20); Step('z'); }
extern "C" void* __fastcall Make(void* self, int, unsigned long unitSize);
#pragma comment(linker, "/alternatename:@Make@12=??0PKCDefaultFileManager@@QAE@K@Z")
static void Blank() { memset(g_raw, 0x33, sizeof g_raw); g_nextBlock = g_hooks = g_breaks = 0; Quiet(); }
static void Test()
{
    Import("CreateThread", Start); Import("Sleep", Nap); g_watch = true; g_manager = &g_m; g_thread = (void*)0x88; Blank(); CHECK(Dirty(Make)(&g_m, 0, 0x8000) == &g_m); ORDER("CnCSStz"); CHECK(!g_hooks && !g_breaks);
    CHECK(*(void**)&g_m == g_managerTable && *(void**)&g_m.m_allocator == g_heapTable && *(void**)&g_m.m_requests == g_queueTable); CHECK(g_map.PAllocator == &g_m.m_allocator && g_map.Root == g_nil && g_map.LastFound == g_nil && g_nil->Left == g_nil && g_nil->Right == g_nil && !g_nil->Parent && !g_nil->Colour);
    Queue& q = g_m.m_requests.m_queue; CHECK(q.m_capacity == 40 && q.m_pSlots == (SFileRequest*)g_block[0] && !q.m_used && !q.m_writeIndex && g_size == 40 * sizeof(SFileRequest)); CHECK(g_m.m_requests.m_mailbox.m_pQueue == &q && g_lastSemaphore == &g_m.m_done && g_initial == 0 && g_maximum == 1); CHECK(g_m.m_hThread == (void*)0x88 && g_m.m_nextKey == 0 && g_m.m_unitSize == 0x8000);
    g_thread = 0; Blank(); Dirty(Make)(&g_m, 0, 1); ORDER("CnCSStHBz"); CHECK(SAID(234, "Could not create thread") && g_hooks == 1 && g_breaks == 1 && g_m.m_hThread == 0); Blank(); g_pfnAssertHook = 0; Dirty(Make)(&g_m, 0, 1); ORDER("CnCSStBz"); g_pfnAssertHook = Sink;
    SWEEP(Blank(), Dirty(Make)(&g_m, 0, 1), !g_sections && !g_semaphores && !g_blocks && !g_texts, 12); LATE(Blank(), Dirty(Make)(&g_m, 0, 1), !g_sections && !g_semaphores && !g_blocks && !g_texts, 1);
}
