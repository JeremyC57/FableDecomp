// Behaviour test for 0x00C4C330: PKRACMasterObject::AddFailure()
// It links the row's own object. Expected from the code of Fable.exe: the failures grow by one under the lock.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, "\n"); }             // what happened, one line each
static void Want(const char* what) { strcat(g_want, what); strcat(g_want, "\n"); }
static void Expect(int line) { if (strcmp(g_log, g_want)) { if (++g_fails < 4) printf("line %d: ran\n%s   expected\n%s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// the master object: +0 sent, +4 come back, +8 failures, +C callback, +10 section (18h bytes), +28 finalised, +2C context
static char g_master[0x30]; static bool g_locked;
static void Set(unsigned sent, unsigned back, unsigned failures, bool finalised) { memset(g_master, 0xAB, sizeof g_master); At<unsigned>(g_master, 0) = sent; At<unsigned>(g_master, 4) = back; At<unsigned>(g_master, 8) = failures; At<bool>(g_master, 0x28) = finalised; }
static bool Is(unsigned sent, unsigned back, unsigned failures, bool finalised) { for (int i = 0x10; i < 0x30; ++i) if (i != 0x28 && g_master[i] != (char)0xAB) return false; return At<unsigned>(g_master, 0) == sent && At<unsigned>(g_master, 4) == back && At<unsigned>(g_master, 8) == failures && At<bool>(g_master, 0x28) == finalised; }
static unsigned* g_watched; static void* g_lock;                                               // the lock logs the counter that the function changes
static void LogLock(const char* what) { char b[32]; if (g_watched) sprintf(b, "%s %u", what, *g_watched); else strcpy(b, what); Log(b); }
extern "C" void* __fastcall Lock(void* lock, void*, void* section) { CHECK(section == g_master + 0x10 && !g_locked); g_locked = true; g_lock = lock; LogLock("lock"); return lock; }
extern "C" void __fastcall Unlock(void* lock) { CHECK(lock == g_lock && g_locked); g_locked = false; LogLock("unlock"); }
#pragma comment(linker, "/alternatename:??0PKCProtectionInstance@@QAE@PAVPKCCriticalSection@@@Z=@Lock@12")
#pragma comment(linker, "/alternatename:??1PKCProtectionInstance@@QAE@XZ=@Unlock@4")
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?AddFailure@PKRACMasterObject@@QAEXXZ")
int main()
{
    for (unsigned n = 0; n < 5; ++n) { Set(7, 3, n, false); g_watched = &At<unsigned>(g_master, 8); Function(g_master); char b[64]; sprintf(b, "lock %u\nunlock %u", n, n + 1); Want(b); Expect(__LINE__); CHECK(Is(7, 3, n + 1, false)); }
    printf(g_fails ? "00c4c330_TEST FAIL\n" : "00c4c330_TEST PASS\n");
    return g_fails ? 1 : 0;
}
