// Behaviour test for 0x00C4C440: PKRACMasterObject::Complete()
// It links the row's own object. Expected from the code of Fable.exe: four checks, each with its own message (lines 29 to 32); then slot 0 of the callback gets `true` when nothing failed, and the context; all under the lock.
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
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?Complete@PKRACMasterObject@@QAEXXZ")
static void __fastcall Reply(void* callback, void*, bool success, void* context); static void* g_table[] = { (void*)Reply }; static void** g_callback = g_table;
static void __fastcall Reply(void* callback, void*, bool success, void* context) { CHECK(callback == &g_callback && context == (void*)0x5678 && g_locked); Log(success ? "reply 1" : "reply 0"); }
static int g_breaks, g_fixAt; static void GiveCallback() { if (++g_breaks == g_fixAt) At<void*>(g_master, 0xC) = &g_callback; }     // the program breaks at a null callback; here one is put in at that moment
int main()
{
    for (int hooked = 0; hooked < 2; ++hooked) { g_hook = hooked ? Hook : 0;
    for (unsigned sent = 0; sent < 4; ++sent) for (unsigned back = 0; back < 4; ++back) for (unsigned failures = 0; failures < 3; ++failures) for (int finalised = 0; finalised < 2; ++finalised) for (int null = 0; null < 2; ++null) {
        Set(sent, back, failures, finalised != 0); At<void*>(g_master, 0xC) = null ? 0 : (void*)&g_callback; At<unsigned>(g_master, 0x2C) = 0x5678; g_onBreak = GiveCallback; g_breaks = 0; g_fixAt = null ? 1 + (sent == 0) + (sent != back) : 0;
        Function(g_master); Want("lock");
        if (sent == 0) WantMessage(".\\PKRACMasterObject.cpp", 29, "No objects have been sent.... deeeerrrr");
        if (sent != back) WantMessage(".\\PKRACMasterObject.cpp", 30, "There are still objects out there...");
        if (null) WantMessage(".\\PKRACMasterObject.cpp", 31, "Null callback");
        if (!finalised) WantMessage(".\\PKRACMasterObject.cpp", 32, "Dependancy list still being created...");
        Want(failures ? "reply 0" : "reply 1"); Want("unlock"); Expect(__LINE__); At<unsigned>(g_master, 0x2C) = 0xABABABAB; CHECK(Is(sent, back, failures, finalised != 0));
    } }
    printf(g_fails ? "00c4c440_TEST FAIL\n" : "00c4c440_TEST PASS\n");
    return g_fails ? 1 : 0;
}
