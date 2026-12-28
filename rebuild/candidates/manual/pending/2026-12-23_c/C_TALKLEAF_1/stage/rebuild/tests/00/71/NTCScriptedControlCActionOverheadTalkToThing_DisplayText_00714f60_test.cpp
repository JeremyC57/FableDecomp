// Behaviour test for 0x00714F60, CActionOverheadTalkToThing::DisplayText, linked with the row's object: a text of 25 characters and more is only marked for scrolling, a shorter
// one goes to the emote icon at once, for the time of the line in seconds and with the fade of 0.3 (3e99999a); without an emote icon nothing is shown.
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Every call the function makes is written down as text and compared with what is wanted.
static char g_log[2048];
static void Note(const char* text, ...)
{
    size_t used = strlen(g_log); if (used > sizeof g_log - 200) return;
    va_list list; va_start(list, text); _vsnprintf(g_log + used, sizeof g_log - used - 1, text, list); va_end(list);
}
struct SText { const wchar_t* text; long length; };                    // what a CWideString of the test points to
static SText g_line[2], g_part;                                        // the texts of the two messages, a part of one
static const SText g_nothing = { L"", 0 };
static const void* g_open[4]; static int g_live = 0;                   // the strings that live
static const char* Name(const SText* t) { return t == &g_line[0] ? "line0" : t == &g_line[1] ? "line1" : t == &g_nothing ? "nothing" : t == &g_part ? "part" : "?"; }
static int Find(const void* s) { int i = 0; while (i < g_live && g_open[i] != s) ++i; return i; }
static void Open(const void* s) { if (g_live == 4 || Find(s) != g_live) Note("made twice; "); else g_open[g_live++] = s; }
static unsigned char g_messages[2 * 0x44];                             // CSubtitledMessage has 0x44 bytes, its text is at +0xC
static unsigned char g_control[8], g_thing[0x4c], g_emote[4], g_wrong[4];
static struct SEntry { long type; void* component; } g_map[3] = { { 0x44, g_wrong }, { 0x45, g_emote }, { 0x46, g_wrong } };   // 0x45 is TCI_EMOTEICON
static union { double align; unsigned char bytes[0x98]; } g_action;
extern "C" { long g_fps = 30; }

extern "C" void* __fastcall CopyText(const SText** self, int, const SText** other)
{
    Open(self); *self = *other; int at = (int)((unsigned char*)other - g_messages);
    if (at != 0xc && at != 0x50) Note("copy of another string; "); Note("copy %s; ", Name(*self)); return self;
}
extern "C" void* __fastcall EmptyText(const SText** self) { Open(self); *self = &g_nothing; Note("empty; "); return self; }
extern "C" void __fastcall DropText(const SText** self) { int i = Find(self); if (i == g_live) Note("a string that does not live; "); else g_open[i] = g_open[--g_live]; Note("drop %s; ", Name(*self)); }
extern "C" long __fastcall Length(const SText** self) { if (Find(self) == g_live) Note("a string that does not live; "); return (*self)->length; }
extern "C" const wchar_t* __fastcall Chars(const SText** self) { if (Find(self) == g_live) Note("a string that does not live; "); return (*self)->text; }
extern "C" void __fastcall SubString(const SText** self, int, const wchar_t* from, long n)
{
    if (Find(self) == g_live || *self != &g_nothing) Note("into another string; ");
    g_part.text = from; g_part.length = n; *self = &g_part; Note("part at %d, %d; ", (int)(from - g_line[1].text), (int)n);
}
extern "C" void* __fastcall Assign(const SText** self, int, const SText** other) { if (Find(self) == g_live || Find(other) == g_live) Note("a string that does not live; "); *self = *other; Note("assign %s; ", Name(*self)); return self; }
extern "C" void __fastcall Emote(void* self, int, long priority, const SText** text, float seconds, float fade)
{
    if (Find(text) == g_live) Note("a string that does not live; ");
    Note("%s %d %s %d/1000 %08x; ", self == g_emote ? "emote" : "another component", (int)priority, Name(*text), (int)(seconds * 1000 + (seconds < 0 ? -0.5 : 0.5)), *(const unsigned*)&fade);
}
static int g_ends = 0;
extern "C" void __fastcall BaseUpdate(unsigned char* self) { Note(self == g_action.bytes ? "base; " : "base of another; "); if (g_ends) self[9] = 1; }
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@EmptyText@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropText@4")
#pragma comment(linker, "/alternatename:?GetLength@CWideString@@QBEJXZ=@Length@4")
#pragma comment(linker, "/alternatename:?GetAsCharArray@CWideString@@QBEPBGXZ=@Chars@4")
#pragma comment(linker, "/alternatename:?SetAsSubString@CWideString@@QAEXPBGJ@Z=@SubString@16")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:?SetEmoteText@CTCEmoteIcon@@QAEXW4EEmotePriority@1@ABVCWideString@@MM@Z=@Emote@24")
#pragma comment(linker, "/alternatename:?Update@CActionTalkBase@NTCScriptedControl@@UAEXXZ=@BaseUpdate@4")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")

// Nothing else of the object runs here.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
#pragma comment(linker, "/alternatename:??8?$CBasicString@D@@QBE_NPBD@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_NotReached")
#pragma comment(linker, "/alternatename:?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@KM_N2@Z=_NotReached")
#pragma comment(linker, "/alternatename:?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@111KM_N2@Z=_NotReached")
#pragma comment(linker, "/alternatename:?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@1111KM_N2@Z=_NotReached")
#pragma comment(linker, "/alternatename:?ToWideString@CCharString@@QBE?AVCWideString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Clear@CSubtitleRenderer@@QAEX_N@Z=_NotReached")
extern "C" void __fastcall Run(void* self);
#pragma comment(linker, "/alternatename:@Run@4=?DisplayText@CActionOverheadTalkToThing@NTCScriptedControl@@MAEXXZ")

static void Put(void* object, int at, long value) { memcpy((char*)object + at, &value, 4); }
static void Build(const wchar_t* line0, const wchar_t* line1, int current, long duration, long counter, bool icon)
{
    const SText* t; int i;
    g_line[0].text = line0; g_line[1].text = line1; for (i = 0; i < 2; ++i) { g_line[i].length = (long)wcslen(g_line[i].text); t = &g_line[i]; memcpy(g_messages + 0x44 * i + 0xc, &t, 4); }
    memset(g_thing, 0, sizeof g_thing); memset(g_thing + 0x20, icon ? 0 : 0xff, 0x24); g_thing[0x28] = icon ? 0x20 : 0xdf;   // the bits of the interfaces: 0x45 only, or all but 0x45
    Put(g_thing, 0x44, (long)g_map); Put(g_thing, 0x48, (long)(g_map + 3)); Put(g_control, 4, (long)g_thing);
    memset(&g_action, 0, sizeof g_action); Put(&g_action, 4, (long)g_control); Put(&g_action, 0x18, counter); Put(&g_action, 0x30, (long)g_messages); Put(&g_action, 0x3c, current); Put(&g_action, 0x48, duration);
    g_log[0] = 0; g_live = 0; g_ends = 0;
}
// scroll, finished: what +0x90 and +0x91 are to be after the call; nothing else of the action may change
static bool Same(const char* where, const char* want, int scroll, int finished, int terminated)
{
    unsigned char before[0x98]; memcpy(before, g_action.bytes, 0x98); Run(&g_action);
    before[0x90] = (unsigned char)scroll; before[0x91] = (unsigned char)finished; before[9] = (unsigned char)terminated;
    if (strcmp(g_log, want) == 0 && g_live == 0 && memcmp(before, g_action.bytes, 0x98) == 0) return true;
    printf("FAIL %s: got '%s', +0x90 %d, +0x91 %d, %d strings left; wanted '%s'\n", where, g_log, g_action.bytes[0x90], g_action.bytes[0x91], g_live, want); return false;
}

int main()
{
    Build(L"Hello there.", L"abcdefghijklmnopqrstuvwxy", 0, 60, 0, true); g_action.bytes[0x90] = g_action.bytes[0x91] = 1;
    if (!Same("a short line", "copy line0; drop line0; copy line0; emote 7 line0 2000/1000 3e99999a; drop line0; ", 0, 0, 0)) return 1;
    Build(L"Hello there.", L"abcdefghijklmnopqrstuvwxy", 1, 60, 0, true); g_action.bytes[0x91] = 1;
    if (!Same("25 characters", "copy line1; drop line1; ", 1, 0, 0)) return 1;
    Build(L"Hello there.", L"abcdefghijklmnopqrstuvwx", 1, -45, 0, true);
    if (!Same("24 characters", "copy line1; drop line1; copy line1; emote 7 line1 -1500/1000 3e99999a; drop line1; ", 0, 0, 0)) return 1;
    Build(L"Hello there.", L"", 0, 60, 0, false); g_action.bytes[0x90] = 1;
    if (!Same("no emote icon", "copy line0; drop line0; ", 0, 0, 0)) return 1;
    printf("00714f60_TEST PASS\n");
    return 0;
}
