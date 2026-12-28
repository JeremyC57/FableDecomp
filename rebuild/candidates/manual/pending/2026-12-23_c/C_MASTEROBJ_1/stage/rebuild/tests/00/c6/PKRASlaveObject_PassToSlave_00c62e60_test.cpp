// Behaviour test for 0x00C62E60: PKRASlaveCallback::ReplyToUser(bool success, void* message)
// It links the row's own object. Expected from the code of Fable.exe: slot 1 of the slave object `message` gets the result and 0; a null slave is reported (line 28).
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
#include <setjmp.h>
extern "C" void __fastcall Function(void* callback, void*, bool success, void* message);
#pragma comment(linker, "/alternatename:@Function@16=?ReplyToUser@PKRASlaveCallback@@UAEX_NPAX@Z")
static void __fastcall NoSlot(void*) { CHECK(false); } static void** g_slave;
static void __fastcall OnComplete(void* p, void*, bool success, long flags) { CHECK(p == &g_slave && flags == 0); Log(success ? "complete 1" : "complete 0"); }
static jmp_buf g_out; static void Leave() { longjmp(g_out, 1); }                             // the program breaks here; going on would call through the null slave
int main()
{
    void* table[] = { (void*)NoSlot, (void*)OnComplete }; g_slave = table;
    for (int success = 0; success < 2; ++success) { Function(0, 0, success != 0, &g_slave); Want(success ? "complete 1" : "complete 0"); Expect(__LINE__); }
    for (int hooked = 0; hooked < 2; ++hooked) { g_hook = hooked ? Hook : 0;
    g_onBreak = Leave; if (!setjmp(g_out)) { Function(0, 0, true, 0); CHECK(false); } WantMessage(".\\PKRASlaveObject.cpp", 28, "Null slave object"); Expect(__LINE__); }
    printf(g_fails ? "00c62e60_TEST FAIL\n" : "00c62e60_TEST PASS\n");
    return g_fails ? 1 : 0;
}
