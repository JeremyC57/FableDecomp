// Behaviour test for 0x00C4C7A0: PKRACMasterObject::ReceiveObject(bool success)
// It links the row's own object. Expected from the code of Fable.exe: one more has come back (reported when all sent ones are back already, line 79), a failure is counted; when all are back and the object is finalised it is completed; all under the lock.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, "\n"); }             // what happened, one line each
static void Want(const char* what) { strcat(g_want, what); strcat(g_want, "\n"); }
static void Expect(int line) { if (strcmp(g_log, g_want)) { if (++g_fails < 4) printf("line %d: ran\n%s   expected\n%s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// the message: the text is built up here, the hook gets it (or does not, when none is set), the text is destroyed, then the program breaks
static char g_nil[] = "nil"; extern "C" { char* g_nilText = g_nil; } static char g_text[512]; static bool g_open; static char g_line[600];
extern "C" void* __fastcall AddText(void* s, const char* text) { CHECK(*(char**)s == g_nil); g_open = true; strcat(g_text, text); return s; }
extern "C" void* __fastcall AddNumber(void* s, long n) { CHECK(*(char**)s == g_nil && g_open); char b[16]; sprintf(b, "%d", (int)n); strcat(g_text, b); return s; }
extern "C" void __fastcall EndText(void* s) { CHECK(*(char**)s == g_nil && g_open); g_open = false; sprintf(g_line, "text %s", g_text); Log(g_line); g_text[0] = 0; }
static void __fastcall Hook(const char* text) { CHECK(text == g_nil && g_open); Log("hook"); }
extern "C" { void (__fastcall* g_hook)(const char*) = Hook; } static void (*g_onBreak)();
extern "C" void* __fastcall Break(void* p) { CHECK(!g_open && p); Log("break"); if (g_onBreak) g_onBreak(); return p; }
static void WantMessage(const char* file, int line, const char* text) { if (g_hook) Want("hook"); sprintf(g_line, "text %s(%d) : %s\n", file, line, text); Want(g_line); Want("break"); }
#pragma comment(linker, "/alternatename:?_afxPchNil@@3PADA=_g_nilText")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@PBD@Z=@AddText@8")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@J@Z=@AddNumber@8")
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=@EndText@4")
#pragma comment(linker, "/alternatename:?g_pfnAssertHook@@3P6IXPBD@ZA=_g_hook")
#pragma comment(linker, "/alternatename:??0CDebugBreak@@QAE@XZ=@Break@4")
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
extern "C" void __fastcall Function(void* object, void*, bool success);
#pragma comment(linker, "/alternatename:@Function@12=?ReceiveObject@PKRACMasterObject@@QAEX_N@Z")
extern "C" void __fastcall Complete(void* p) { CHECK(p == g_master && g_locked); Log("complete"); }
#pragma comment(linker, "/alternatename:?Complete@PKRACMasterObject@@QAEXXZ=@Complete@4")
int main()
{
    for (int hooked = 0; hooked < 2; ++hooked) { g_hook = hooked ? Hook : 0;
    for (unsigned sent = 0; sent < 4; ++sent) for (unsigned back = 0; back < 5; ++back) for (int success = 0; success < 2; ++success) for (int finalised = 0; finalised < 2; ++finalised) {
        Set(sent, back, 5, finalised != 0); g_watched = &At<unsigned>(g_master, 4); Function(g_master, 0, success != 0); char b[32]; sprintf(b, "lock %u", back); Want(b);
        if (back >= sent) WantMessage(".\\PKRACMasterObject.cpp", 79, "No room for this received object... sniff sniff");
        if (back + 1 == sent && finalised) Want("complete");
        sprintf(b, "unlock %u", back + 1); Want(b); Expect(__LINE__); CHECK(Is(sent, back + 1, success ? 5 : 6, finalised != 0));
    } }
    printf(g_fails ? "00c4c7a0_TEST FAIL\n" : "00c4c7a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
