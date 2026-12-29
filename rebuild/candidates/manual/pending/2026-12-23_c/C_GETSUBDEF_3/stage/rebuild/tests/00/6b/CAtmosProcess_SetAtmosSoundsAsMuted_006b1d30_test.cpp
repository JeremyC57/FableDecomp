// Behaviour test for 0x006B1D30: CAtmosProcess::SetAtmosSoundsAsMuted(muted, time) -- muting fades both halves of every sound theme out; the other way the day and night sounds are chosen anew
// Muted and not, with and without a sound manager, 0 to 3 themes, other holders of the themes or none; the name of a theme gives the theme or another definition.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }
struct Text { const char* Chars; unsigned long Length; }; static int g_strings; static void* g_manager[64];
static void NewText(Text** self, const char* text) { Text* t = new Text; t->Chars = _strdup(text); t->Length = strlen(text); *self = t; ++g_strings; }
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); NewText(self, text); return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); free((void*)(*self)->Chars); delete *self; *self = 0; --g_strings; }
extern "C" void* __fastcall GetGame() { return g_manager; }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GetGame@0")

static void* g_themeTable[16]; static char g_theme[4][0x80]; static long g_count, g_others;            // g_others: what others hold of each theme; 0 = the row's own handle is the last
extern "C" { char g_table[4]; }
static void __fastcall DeleteTheme(void* t) { LogF("gone%d", ((char*)t - g_theme[0]) / 0x80); }
static void* __fastcall GetThemeName(void* t, void*, long* result) { *result = 100 + ((char*)t - g_theme[0]) / 0x80; return result; }
static void SetThemes(long count, long others)
{
    int i; for (i = 0; i < 16; ++i) g_themeTable[i] = (void*)Wrong; g_themeTable[1] = (void*)DeleteTheme; g_themeTable[10] = (void*)GetThemeName; memset(g_theme, 0, sizeof g_theme);
    for (i = 0; i < 4; ++i) { At<void*>(g_theme[i], 0) = g_themeTable; At<long>(g_theme[i], 4) = others; } g_count = count; g_others = others;
}
static bool ThemesFree() { for (int i = 0; i < 4; ++i) if (At<long>(g_theme[i], 4) != g_others) return false; return g_strings == 0; }
extern "C" long __fastcall CountThemes(void* manager, void*, Text** type) { CHECK(manager == g_manager && !strcmp((*type)->Chars, "SOUND_THEME")); return g_count; }
extern "C" void** __fastcall GetTheme(void* manager, void*, void** result, Text** type, long index) { CHECK(manager == g_manager && !strcmp((*type)->Chars, "SOUND_THEME") && index > 0 && index < g_count); *result = g_theme[index]; ++At<long>(g_theme[index], 4); return result; }
#pragma comment(linker, "/alternatename:?GetNoInstantiatedDefsOfType@CDefinitionManager@@QBEJABVCCharString@@@Z=@CountThemes@12")
#pragma comment(linker, "/alternatename:?GetPDefFromClassIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@J@Z=@GetTheme@20")
extern "C" void* __fastcall GetText(void* table, void*, Text** result, long index) { CHECK(table == g_table); char t[20]; sprintf(t, "T%d", index - 100); NewText(result, t); return result; }
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_g_table")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@GetText@16")

extern "C" void __fastcall Function(void* self, void* edx, bool muted, float time);
#pragma comment(linker, "/alternatename:@Function@16=?SetAtmosSoundsAsMuted@CAtmosProcess@@QAEX_NM@Z")
extern "C" { void* g_sound; } static void* g_soundTable[48]; static void* g_manager2[2] = { g_soundTable, 0 }; static char g_self[0x20]; static float g_fade; static bool g_was, g_apart; static void* g_namedTable[16]; static void* g_named[2];
static void __fastcall DeleteNamed(void* d) { CHECK(d == g_named); Log("named-gone"); }
extern "C" void** __fastcall FindTheme(void* manager, void*, void** result, Text** name) { int i = (*name)->Chars[1] - '0'; CHECK(manager == g_manager && (*name)->Chars[0] == 'T' && i > 0 && i < g_count); if (g_apart) { *result = g_named; ++At<long>(g_named, 4); return result; } *result = g_theme[i]; ++At<long>(g_theme[i], 4); return result; }
static void __fastcall SetGain(void* self, void*, Text** from, Text** to, float gain, float time) { CHECK(self == g_manager2 && time == g_fade); LogF("%s:%s=%g", (*from)->Chars, (*to)->Chars, gain); }
extern "C" void __fastcall Update(void* self) { CHECK(self == g_self && At<bool>(self, 9) == g_was); Log("daynight"); }
#pragma comment(linker, "/alternatename:?PSoundManager@@3PAVCASoundManager@@A=_g_sound")
#pragma comment(linker, "/alternatename:?GetPDefFromInstantiationName@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@@Z=@FindTheme@16")
#pragma comment(linker, "/alternatename:?UpdateDayNightAtmosSounds@CAtmosProcess@@AAEXXZ=@Update@4")
int main()
{
    int i; for (i = 0; i < 48; ++i) g_soundTable[i] = (void*)Wrong; g_soundTable[40] = (void*)SetGain; for (i = 0; i < 16; ++i) g_namedTable[i] = (void*)Wrong; g_namedTable[1] = (void*)DeleteNamed;
    for (int k = 0; k < 128; ++k) {
        bool muted = (k & 1) != 0, sound = (k & 2) != 0; int others = k >> 2 & 1; g_was = (k & 8) != 0; long count = k >> 4 & 3; g_apart = k >= 64; g_named[0] = g_namedTable; g_named[1] = 0; g_fade = k * 0.5f; g_sound = sound ? g_manager2 : 0; SetThemes(count, others);
        memset(g_self, 0x5A, sizeof g_self); At<long>(g_self, 0) = 2; At<bool>(g_self, 9) = g_was;
        char want[400] = ""; if (!muted) strcpy(want, "daynight "); else for (long i = 1; i < count; ++i) { if (sound) sprintf(want, "%sT%d:DAY=0 %sT%d:NIGHT=0 %s", _strdup(want), i, g_apart ? "named-gone " : "", i, g_apart ? "named-gone " : ""); if (!others) sprintf(want + strlen(want), "gone%d ", i); }
        Function(g_self, 0, muted, g_fade); EXPECT(want); CHECK(ThemesFree() && g_named[1] == 0); CHECK(At<long>(g_self, 0) == (muted ? 0 : 2) && At<bool>(g_self, 9) == muted);
    }
    printf(g_fails ? "006b1d30_TEST FAIL\n" : "006b1d30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
