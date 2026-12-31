// Behaviour test for 0x00C31560 CDriverRecordMap::CreateEntry: links the row's object. A record of 0x30 bytes is made from the number and added through slot 9; without memory the line is written and the null record is added.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CDebugBreak@@QAE@XZ=@Break@4")
#pragma comment(linker, "/alternatename:??0SDriverRecord@@QAE@K@Z=@Make@12")
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=@StringGone@4")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@J@Z=@AddLong@8")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@PBD@Z=@AddText@8")
#pragma comment(linker, "/alternatename:?_afxPchNil@@3PADA=_g_nil")
#pragma comment(linker, "/alternatename:?g_pfnAssertHook@@3P6IXPBD@ZA=_g_hook")
#pragma comment(linker, "/alternatename:@CreateRow@12=?CreateEntry@CDriverRecordMap@@QAEPAUSDriverRecord@@PBK@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
static char g_none[1], g_line[512], g_said[512]; static int g_gone, g_breaks, g_hooks;
struct Str { char* text; };
extern "C" {
char* g_nil = g_none;
Str* __fastcall AddText(Str* s, const char* t) { if (s->text == g_none) { g_line[0] = 0; s->text = g_line; } WANT(s->text == g_line); strcat(g_line, t); return s; }
Str* __fastcall AddLong(Str* s, long v) { sprintf(g_line + strlen(g_line), "%ld", v); return s; }
void __fastcall StringGone(Str* s) { WANT(s->text == g_line); ++g_gone; }
void __fastcall Hook(const char* t) { WANT(g_gone == g_hooks); ++g_hooks; strcat(g_said, t); }      // the line is written while its string lives
void (__fastcall* g_hook)(const char*) = Hook;
void* __fastcall Break(void* s) { WANT(g_gone == g_hooks || g_hook == 0); ++g_breaks; return s; }
}
static void Clear() { g_said[0] = 0; g_gone = g_breaks = g_hooks = 0; g_hook = Hook; }
struct Map { void** vft; };
extern "C" void* __fastcall CreateRow(Map* self, int, const unsigned long* number);
static char g_record[0x40]; static bool g_full; static int g_made, g_added; static void* g_got; static Map g_map; static void* g_table[20];
void* __cdecl operator new(size_t size) { WANT(size == 0x30); return g_full ? 0 : g_record; }
void __cdecl operator delete(void*) { WANT(!"nothing is freed"); }
extern "C" void* __fastcall Make(void* self, int, unsigned long number) { WANT(self == g_record && number == 77 && g_added == 0); ++g_made; return self; }
static long __fastcall Add(Map* self, int, void* record) { WANT(self == &g_map); ++g_added; g_got = record; return 5; }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
int main()
{
    unsigned long number = 77;
    for (int i = 0; i < 20; ++i) g_table[i] = (void*)NotASlot;
    g_table[9] = (void*)Add; g_map.vft = g_table;
    WANT(CreateRow(&g_map, 0, &number) == g_record); WANT(g_made == 1 && g_added == 1 && g_got == g_record && g_breaks == 0 && g_hooks == 0 && g_gone == 0);
    g_full = true; g_added = 0;
    WANT(CreateRow(&g_map, 0, &number) == 0); WANT(g_made == 1 && g_added == 1 && g_got == 0 && g_breaks == 1 && g_gone == 1);
    WANT(strcmp(g_said, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoMap.h(40) : EMEM\n") == 0);
    Clear(); g_hook = 0; g_added = 0;                    // no hook: nothing is written, the rest stays
    WANT(CreateRow(&g_map, 0, &number) == 0); WANT(g_added == 1 && g_breaks == 1 && g_gone == 1 && g_said[0] == 0);
    printf(g_bad ? "00c31560_TEST FAIL\n" : "00c31560_TEST PASS\n");
    return g_bad ? 1 : 0;
}
