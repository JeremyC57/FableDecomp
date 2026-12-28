// Behaviour test for 0x00C1DB60: CUserMailboxCallback::ReplyToUser(bool success, void* context)
// It links the row's own object. Expected from the code of Fable.exe: the answer {success, context} is sent to the mailbox at +4; when the mailbox does not take it that is reported (line 41).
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
extern "C" void __fastcall Function(void* callback, void*, bool success, void* context);
#pragma comment(linker, "/alternatename:@Function@16=?ReplyToUser@CUserMailboxCallback@@UAEX_NPAX@Z")
static long g_full; static int g_mailbox; static void* g_callback[3] = { 0, &g_mailbox, 0 };
extern "C" long __fastcall Send(void* mailbox, void*, const void* reply) { CHECK(mailbox == &g_mailbox); char b[48]; sprintf(b, "send %d %x", At<bool>((void*)reply, 0), At<unsigned>((void*)reply, 4)); Log(b); return g_full; }
#pragma comment(linker, "/alternatename:?Send@?$PKCMailbox@USFileReply@@@@QAEJPBUSFileReply@@@Z=@Send@12")
int main()
{
    for (int hooked = 0; hooked < 2; ++hooked) { g_hook = hooked ? Hook : 0;
    for (g_full = 0; g_full < 2; ++g_full) for (int success = 0; success < 2; ++success) { Function(g_callback, 0, success != 0, (void*)0x4321); Want(success ? "send 1 4321" : "send 0 4321"); if (g_full) WantMessage("d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCASyncFileReader.h", 41, "Cannot reply to the user mailbox"); Expect(__LINE__); } }
    printf(g_fails ? "00c1db60_TEST FAIL\n" : "00c1db60_TEST PASS\n");
    return g_fails ? 1 : 0;
}
