// Behaviour test of 0x00C1B6B0, run on the object of the unit: slot 1 of the table: destroys the manager, frees it only when bit 0 is set, returns it.
#define ROW "00c1b6b0"
#define PASS "CLandscapeBackgroundPatch_00c1b6b0_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
extern "C" void* g_managerTable[2];      // class table 0x012B30E4
#pragma comment(linker, "/alternatename:_g_managerTable=??_7PKCDefaultFileManager@@6B@")
static int g_naps; static void* g_closed; static void __stdcall Nap(unsigned long ms) { CHECK(ms == 100); ++g_naps; Step('z'); if (g_naps == 2) g_m.m_requests.m_queue.m_used = 3; } static int __stdcall Shut(void* h) { g_closed = h; Step('h'); return 1; }
static void Ready(bool full) { Clear(); g_naps = 0; g_m.m_hThread = (void*)0x77; g_m.m_requests.m_queue.m_pSlots = (SFileRequest*)g_block[40]; g_m.m_requests.m_queue.m_used = full ? 4 : 0; g_sections = 2; g_semaphores = 2; g_blocks = 1; }
static void Test()
{
    typedef void* (__fastcall* End)(void* self, int, unsigned int flags); Import("Sleep", Nap); Import("CloseHandle", Shut); g_watch = true;
    for (unsigned int f = 0; f < 4; ++f) { Ready(false); CHECK(Dirty((End)g_managerTable[1])(&g_m, 0, f) == &g_m); ORDER(f & 1 ? "LRUWhsscdcd" : "LRUWhsscdc"); CHECK(g_deleted == (f & 1 ? (void*)&g_m : (void*)g_block[40]) && !g_sections && !g_semaphores); }
}
