// Behaviour test for 0x00C388A0 CInstance::CheckFrameStreamer: links the row's object. A missing streamer and a wrong state are each reported; the free frame comes from slot 3 only when slot 1 counts one.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CDebugBreak@@QAE@XZ=@Break@4")
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=@StringGone@4")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@J@Z=@AddLong@8")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@PBD@Z=@AddText@8")
#pragma comment(linker, "/alternatename:?_afxPchNil@@3PADA=_g_nil")
#pragma comment(linker, "/alternatename:?g_pfnAssertHook@@3P6IXPBD@ZA=_g_hook")
#pragma comment(linker, "/alternatename:@CheckRow@4=?CheckFrameStreamer@CInstance@@QAEJXZ")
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
struct Streamer { void** vft; };
extern "C" long __fastcall CheckRow(void* self);
static long g_state[0x200 / 4]; static Streamer g_streamer; static void* g_table[12]; static long g_free; static int g_frames;
static long __fastcall FreeCount(Streamer* s) { WANT(s == &g_streamer); return g_free; }
static void* __fastcall Frame(Streamer* s) { WANT(s == &g_streamer); ++g_frames; return &g_free; }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
extern "C" void __fastcall LateStreamer(const char* t) { Hook(t); *(Streamer**)((char*)g_state + 0x16c) = &g_streamer; }      // the row reads the member again after the report
int main()
{
    for (int i = 0; i < 12; ++i) g_table[i] = (void*)NotASlot;
    g_table[1] = (void*)FreeCount; g_table[3] = (void*)Frame; g_streamer.vft = g_table;
    long& state = g_state[0xf8 / 4]; Streamer*& streamer = *(Streamer**)((char*)g_state + 0x16c);
    state = 2; streamer = &g_streamer; g_free = 2;
    WANT(CheckRow(g_state) == (long)&g_free && g_frames == 1 && g_hooks == 0 && g_breaks == 0);
    g_free = 0; WANT(CheckRow(g_state) == 0 && g_frames == 1 && g_hooks == 0);
    state = 3; g_free = 1; WANT(CheckRow(g_state) == (long)&g_free && g_frames == 2 && g_hooks == 1 && g_breaks == 1 && g_gone == 1);
    WANT(strcmp(g_said, ".\\CInstance.cpp(9) : ESTATE\n") == 0);
    Clear(); streamer = 0; g_hook = LateStreamer; WANT(CheckRow(g_state) == (long)&g_free && g_hooks == 2 && g_breaks == 2 && g_gone == 2);
    WANT(strcmp(g_said, ".\\CInstance.cpp(8) : Null frame streamer\n.\\CInstance.cpp(9) : ESTATE\n") == 0);
    Clear(); g_hook = 0; WANT(CheckRow(g_state) == (long)&g_free && g_breaks == 1 && g_gone == 1 && g_said[0] == 0);
    printf(g_bad ? "00c388a0_TEST FAIL\n" : "00c388a0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
