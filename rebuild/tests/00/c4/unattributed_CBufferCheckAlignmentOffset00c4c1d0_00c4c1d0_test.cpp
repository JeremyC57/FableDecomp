// Behaviour test for 0x00C4C1D0 CRACBuffer::CheckAlignmentOffset: links the row's object. The quotient by the alignment at +0x0C; a remainder is reported with both numbers.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CDebugBreak@@QAE@XZ=@Break@4")
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=@StringGone@4")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@J@Z=@AddLong@8")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@K@Z=@AddNumber@8")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@PBD@Z=@AddText@8")
#pragma comment(linker, "/alternatename:?_afxPchNil@@3PADA=_g_nil")
#pragma comment(linker, "/alternatename:?g_pfnAssertHook@@3P6IXPBD@ZA=_g_hook")
#pragma comment(linker, "/alternatename:@CheckRow@12=?CheckAlignmentOffset@CRACBuffer@@QAEKK@Z")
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
extern "C" unsigned long __fastcall CheckRow(void* self, int, unsigned long bytes);
extern "C" Str* __fastcall AddNumber(Str* s, unsigned long v) { sprintf(g_line + strlen(g_line), "%lu", v); return s; }
static unsigned long g_buffer[8] = { 101, 102, 103, 2048, 105, 106, 107, 108 };
int main()
{
    WANT(CheckRow(g_buffer, 0, 6144) == 3 && CheckRow(g_buffer, 0, 0) == 0 && g_hooks == 0 && g_breaks == 0 && g_gone == 0);
    WANT(CheckRow(g_buffer, 0, 0xfffff800u) == 0x1fffff && g_hooks == 0);
    WANT(CheckRow(g_buffer, 0, 0xffffffffu) == 0x1fffff && g_hooks == 1 && g_breaks == 1 && g_gone == 1);
    WANT(strcmp(g_said, ".\\PKRACBuffer.cpp(81) : your byte request (4294967295) was not aligned to 2048\n") == 0);
    Clear(); g_hook = 0; WANT(CheckRow(g_buffer, 0, 2049) == 1 && g_breaks == 1 && g_gone == 1 && g_said[0] == 0);
    printf(g_bad ? "00c4c1d0_TEST FAIL\n" : "00c4c1d0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
