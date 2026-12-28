// Behaviour test for 0x00C1DA30: PKCMailbox<SFileReply>::Receive()
// It links the row's own object. Expected from the code of Fable.exe: the semaphore at +1C is waited for, then under the lock of the mailbox slot 0 of the queue (+18) gives the item to the place of the result; an empty queue (slot 2) is reported first (line 63).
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
extern "C" void* __fastcall Function(void* mailbox, void*, void* place);
#pragma comment(linker, "/alternatename:@Function@12=?Receive@?$PKCMailbox@USFileReply@@@@QAE?AUSFileReply@@XZ")
static char g_mailbox[0x20]; static bool g_locked2; static unsigned long g_count; static void* g_place2;
extern "C" void __fastcall Wait(void* p) { CHECK(p == g_mailbox + 0x1C && !g_locked2); Log("wait"); }
extern "C" void* __fastcall Lock(void* lock, void*, void* section) { CHECK(section == g_mailbox && !g_locked2); g_locked2 = true; Log("lock"); return lock; }
extern "C" void __fastcall Unlock(void*) { CHECK(g_locked2); g_locked2 = false; Log("unlock"); }
static void __fastcall NoSlot(void*) { CHECK(false); }
static unsigned long __fastcall Count(void*) { CHECK(g_locked2); Log("count"); return g_count; }
static void* __fastcall Pop(void*, void*, void* place) { CHECK(g_locked2 && place == g_place2); Log("pop"); At<bool>(place, 0) = true; At<long>(place, 4) = 0x1234; return place; }
#pragma comment(linker, "/alternatename:?Wait@PKCSemaphore@@QAEXXZ=@Wait@4")
#pragma comment(linker, "/alternatename:??0PKCProtectionInstance@@QAE@PAVPKCCriticalSection@@@Z=@Lock@12")
#pragma comment(linker, "/alternatename:??1PKCProtectionInstance@@QAE@XZ=@Unlock@4")
int main()
{
    for (int hooked = 0; hooked < 2; ++hooked) { g_hook = hooked ? Hook : 0;
    void* table[] = { (void*)Pop, (void*)NoSlot, (void*)Count, (void*)NoSlot }; void** queue = table; At<void*>(g_mailbox, 0x18) = &queue; long place[4]; g_place2 = place + 1;
    for (int n = 0; n < 4; ++n) { g_count = n == 3 ? 0x80000000 : n; memset(place, 0, sizeof place); CHECK(Function(g_mailbox, 0, place + 1) == place + 1); CHECK(!place[0] && At<bool>(place, 4) && place[2] == 0x1234 && !place[3]);
        Want("wait"); Want("lock"); Want("count"); if (!g_count) WantMessage("d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCMailbox.h", 63, "the queue is out of step with the mailbox handler"); Want("pop"); Want("unlock"); Expect(__LINE__); } }
    printf(g_fails ? "00c1da30_TEST FAIL\n" : "00c1da30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
