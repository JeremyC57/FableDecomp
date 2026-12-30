// Links the row's object: CBankFileAsyncData::WaitUntilFinished(). Expected: true at once when the bank is loaded or the data are there; else the buffer is made (false when that fails), the data are no longer aborted, the aborted reads start again, the lock is let go and the threaded file is waited for.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" bool __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?WaitUntilFinished@CBankFileAsyncData@@QAE_NXZ")
static char g_data[0x60], g_bank[0x200], g_file[4], g_steps[16]; static int g_step; static bool g_buffer; static void* g_lock; static void Step(char c) { g_steps[g_step++] = c; }
static int g_locks, g_held;
#pragma comment(linker, "/alternatename:??0CCriticalSectionLock@@QAE@AAU_RTL_CRITICAL_SECTION@@_N@Z=@Lock@16")
extern "C" void* __fastcall Lock(void* self, int, void* section, int wait) { CHECK((char)wait == 0); ++g_locks; ++g_held; CHECK(section == g_bank + 0x14C); At<void*>(self, 0) = section; At<int>(self, 4) = 1; g_lock = self; return self; }
#pragma comment(linker, "/alternatename:??1CCriticalSectionLock@@QAE@XZ=@Unlock@4")
extern "C" void __fastcall Unlock(void* self) { CHECK(self == g_lock); if (At<int>(self, 4)) --g_held; At<int>(self, 4) = 0; g_lock = 0; }
#pragma comment(linker, "/alternatename:?Release@CCriticalSectionLock@@QAEXXZ=@Release@4")
extern "C" void __fastcall Release(void* self) { CHECK(self == g_lock && g_held == 1); --g_held; At<int>(self, 4) = 0; Step('U'); }
#pragma comment(linker, "/alternatename:?SetupBuffer@CBankFileAsyncData@@AAE_N_N@Z=@SetupBuffer@12")
extern "C" bool __fastcall SetupBuffer(void* self, int, int blocking) { CHECK(self == g_data && (char)blocking == 1 && g_held == 1); CHECK(g_data[0x46] == 7); Step('B'); return g_buffer; }
#pragma comment(linker, "/alternatename:?RestartAbortedReads@CBankFileAsync@@AAEXXZ=@Restart@4")
extern "C" void __fastcall Restart(void* self) { CHECK(self == g_bank && g_held == 1); CHECK(g_data[0x46] == 0); At<unsigned long>(g_data, 0x18) = 0x80000005u; Step('R'); }
#pragma comment(linker, "/alternatename:?WaitForObjectToFinish@CThreadedFile@@QAEXK@Z=@Wait@12")
extern "C" void __fastcall Wait(void* self, int, unsigned long uid) { CHECK(self == g_file && uid == 0x80000005u && g_held == 0); Step('W'); }
int main()
{
    int i;
    for (i = 0; i < 8; ++i) {
        std::memset(g_data, 7, sizeof g_data); std::memset(g_bank, 0x22, sizeof g_bank); At<void*>(g_data, 0x28) = g_bank; At<void*>(g_bank, 0x110) = g_file; g_bank[0x149] = (char)(i & 1); g_data[0x44] = (char)(i >> 1 & 1); g_buffer = (i & 4) != 0; g_step = g_locks = g_held = 0; std::memset(g_steps, 0, sizeof g_steps);
        bool done = Row(g_data); bool ready = (i & 3) != 0; CHECK(done == (ready || g_buffer)); CHECK(std::strcmp(g_steps, ready ? "" : g_buffer ? "BRUW" : "B") == 0);
        CHECK(g_locks == 1 && g_held == 0 && g_lock == 0); CHECK(g_data[0x46] == (!ready && g_buffer ? 0 : 7)); CHECK(g_data[0x45] == 7 && g_data[0x47] == 7);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009d5b60_TEST PASS\n");
    return 0;
}
