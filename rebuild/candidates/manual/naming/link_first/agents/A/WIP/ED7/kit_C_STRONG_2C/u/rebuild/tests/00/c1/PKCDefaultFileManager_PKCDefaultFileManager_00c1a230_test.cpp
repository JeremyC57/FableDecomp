// Behaviour test of 0x00C1A230, run on the object of the unit: asks the reading thread to end (key -1, as often as the queue is full: line 247, 100 ms), waits for it, closes the thread and destroys the members from the last to the first.
#define ROW "00c1a230"
#define PASS "00c1a230_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
extern "C" void* g_baseTable[2];      // class table 0x012B2FB8
#pragma comment(linker, "/alternatename:_g_baseTable=??_7PKCFileManager@@6B@")
static int g_naps; static void* g_closed; static void __stdcall Nap(unsigned long ms) { CHECK(ms == 100); ++g_naps; Step('z'); if (g_naps == 2) g_m.m_requests.m_queue.m_used = 3; } static int __stdcall Shut(void* h) { g_closed = h; Step('h'); return 1; }
static void Ready(bool full) { Clear(); g_naps = 0; g_m.m_hThread = (void*)0x77; g_m.m_requests.m_queue.m_pSlots = (SFileRequest*)g_block[40]; g_m.m_requests.m_queue.m_used = full ? 4 : 0; g_sections = 2; g_semaphores = 2; g_blocks = 1; }
static void Test()
{
    Import("Sleep", Nap); Import("CloseHandle", Shut); g_watch = true;
    Ready(false); Dirty(&g_m)->PKCDefaultFileManager::~PKCDefaultFileManager(); ORDER("LRUWhsscdc"); CHECK(!g_naps && ((SFileRequest*)g_block[40])[0].m_key == 0xffffffff && g_closed == (void*)0x77 && !g_sections && !g_semaphores && !g_blocks && g_deleted == g_block[40] && g_lastSection == &g_m.m_lock && *(void**)&g_m == g_baseTable);
    Ready(true); Dirty(&g_m)->PKCDefaultFileManager::~PKCDefaultFileManager(); ORDER("LUzHLUzHLRUWhsscdc"); CHECK(g_naps == 2 && g_hooks == 2 && SAID(247, "Wait to send quit command...") && !g_texts && !g_locks);
    Ready(true); g_pfnAssertHook = 0; Dirty(&g_m)->PKCDefaultFileManager::~PKCDefaultFileManager(); ORDER("LUzLUzLRUWhsscdc");
    SWEEP(Ready(true), Dirty(&g_m)->PKCDefaultFileManager::~PKCDefaultFileManager(), !g_locks && !g_texts && !g_sections && !g_semaphores && !g_blocks, 10); LATE(Ready(false), Dirty(&g_m)->PKCDefaultFileManager::~PKCDefaultFileManager(), !g_locks && !g_sections && !g_semaphores && !g_blocks, 5);
}
