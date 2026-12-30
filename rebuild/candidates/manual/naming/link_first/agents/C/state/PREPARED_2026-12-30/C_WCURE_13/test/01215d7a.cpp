// Links the row's object: the unwind code of PKCBufferedReader::WaitForSlot(slot), which ends the message's string when an exception leaves the function, and the function round it. A slot out of range makes a message for the hook and a stop in the
// debugger; then answers are taken until the slot is free; true: every answer needed was already there. The mailbox, the string and the stop are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Mailbox { long Word[8]; }; struct Reader { unsigned long A; unsigned char* Owners; unsigned long B[3]; unsigned long Slots; unsigned long C[12]; Mailbox Box; long Outstanding; unsigned long After; };
static Reader g_reader; static unsigned char g_owners[24]; static int g_answers[24], g_n = 0, g_at = 0, g_counts = 0, g_strings = 0, g_breaks = 0, g_hooks = 0; static char g_text[256]; static bool g_late = false; static int g_late_at = 0; static bool g_throw = false;
extern "C" const char* PchNil; const char* PchNil = "nil"; extern "C" void (__fastcall* AssertHook)(const char*);
static void __fastcall Hook(const char* text) { CHECK(std::strcmp(text, "nil") == 0 && g_strings == 1); ++g_hooks; if (g_throw) throw 5; }
void (__fastcall* AssertHook)(const char*) = Hook;
extern "C" const char** __fastcall PutText(const char** string, const char* text) { CHECK(*string == PchNil); if (!g_strings) g_strings = 1; std::strcat(g_text, text); return string; }
extern "C" const char** __fastcall PutLong(const char** string, long value) { CHECK(*string == PchNil && g_strings == 1); std::sprintf(g_text + std::strlen(g_text), "%ld", value); return string; }
extern "C" const char** __fastcall PutUlong(const char** string, unsigned long value) { CHECK(*string == PchNil && g_strings == 1); std::sprintf(g_text + std::strlen(g_text), "%lu", value); return string; }
extern "C" void __fastcall StringGone(const char** string, int) { CHECK(*string == PchNil && g_strings == 1); g_strings = 0; }
extern "C" void* __fastcall DebugBreak(void* self, int) { CHECK(g_strings == 0); ++g_breaks; return self; }
extern "C" long __fastcall GetCount(void* self, int) { CHECK(self == &g_reader.Box); ++g_counts; return g_late && g_at == g_late_at ? 0 : g_n - g_at; }
extern "C" unsigned long __fastcall GetResult(void* self, int) { CHECK(self == &g_reader.Box && (g_at < g_n || g_late)); return g_answers[g_at++]; }
extern "C" int __fastcall Row(Reader* self, int, unsigned long slot);
#pragma comment(linker, "/alternatename:@Row@12=?WaitForSlot@PKCBufferedReader@@QAE_NK@Z")
#pragma comment(linker, "/alternatename:?_afxPchNil@@3PADA=_PchNil")
#pragma comment(linker, "/alternatename:?g_pfnAssertHook@@3P6IXPBD@ZA=_AssertHook")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@PBD@Z=@PutText@8")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@J@Z=@PutLong@8")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@K@Z=@PutUlong@8")
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:??0CDebugBreak@@QAE@XZ=@DebugBreak@8")
#pragma comment(linker, "/alternatename:?GetCount@PKCMailbox@@QAEJXZ=@GetCount@8")
#pragma comment(linker, "/alternatename:?GetResult@PKCMailbox@@QAEKXZ=@GetResult@8")
static void Setup(unsigned long slots, int outstanding, int answers) { std::memset(&g_reader, 0x5A, sizeof(g_reader)); std::memset(g_owners, 0xFF, sizeof(g_owners)); g_reader.Owners = g_owners; g_reader.Slots = slots; g_reader.Outstanding = outstanding; g_n = answers; g_at = g_counts = g_strings = g_breaks = g_hooks = 0; g_text[0] = 0; }
static void Give(unsigned char* owners, unsigned long slots, unsigned long request) { unsigned long i; for (i = 0; i < slots; ++i) { unsigned long s = (i + request) % slots; if (owners[s] != request) break; owners[s] = 0xFF; } }      // the slots of the request, from its own on, up to the first one of another
int main()
{
    int slot, free, ready, i; unsigned char want[24];
    for (slot = 0; slot < 8; ++slot) for (free = 0; free < 2; ++free) for (ready = 0; ready < 6; ++ready) {      // six requests; ready: answers there when the function asks, the others come later
        Setup(8, 6, 6); for (i = 0; i < 8; ++i) g_owners[i] = (unsigned char)(i == 1 ? 0 : i == 6 ? 5 : i); if (free) g_owners[slot] = 0xFF; static const int order[6] = { 3, 0, 7, 5, 2, 4 }; for (i = 0; i < 6; ++i) g_answers[i] = order[i]; std::memcpy(want, g_owners, 24); int taken = 0;
        while (want[slot] != 0xFF && taken < 6) Give(want, 8, order[taken++]); if (want[slot] != 0xFF) { continue; } g_n = ready > taken ? ready : taken; CHECK((Row(&g_reader, 0, slot) & 255) == 1); CHECK(g_at == taken && g_counts == taken && g_reader.Outstanding == 6 - taken && std::memcmp(want, g_owners, 24) == 0 && g_text[0] == 0 && g_breaks == 0);
    }
    { Setup(8, 2, 0); g_n = 0; g_owners[4] = 4; g_answers[0] = 4; g_late = true; CHECK((Row(&g_reader, 0, 4) & 255) == 0 && g_owners[4] == 0xFF && g_counts == 1 && g_reader.Outstanding == 1); g_late = false; }      // the answer is not there yet when the function asks
    { Setup(8, 2, 2); g_owners[4] = 4; g_owners[2] = 2; g_answers[0] = 2; g_answers[1] = 4; g_late_at = 0; g_late = true; CHECK((Row(&g_reader, 0, 4) & 255) == 0 && g_counts == 2 && g_reader.Outstanding == 0); g_late = false; }
    for (i = 0; i < 2; ++i) { AssertHook = i ? Hook : 0; Setup(8, 1, 0); CHECK((Row(&g_reader, 0, 8 + i * 5) & 255) == 1); CHECK(std::strcmp(g_text, i ? ".\\PKCBufferedReader.cpp(84) : Error: Request number (13) out of scope (8)\n" : ".\\PKCBufferedReader.cpp(84) : Error: Request number (8) out of scope (8)\n") == 0 && g_breaks == 1 && g_hooks == i && g_strings == 0 && g_counts == 0); }
    AssertHook = Hook; g_throw = true; { Setup(8, 1, 0); int caught = 0; try { Row(&g_reader, 0, 9); } catch (int x) { caught = x; } CHECK(caught == 5 && g_hooks == 1 && g_strings == 0 && g_breaks == 0); }      // the row: the string ends on the way out
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("01215d7a_TEST PASS\n");
    return 0;
}
