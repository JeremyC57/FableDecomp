// Behaviour test for 0x006B1A20: CAtmosProcess::UpdateDayNightAtmosSounds() -- at the change from night to day, or back, every sound theme is mixed to its other half
// Muted or not, all three states, day and night sounds, 0 to 3 themes, other holders of the themes or none.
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

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?UpdateDayNightAtmosSounds@CAtmosProcess@@AAEXXZ")
extern "C" { void* g_game[16]; } static void* g_world[16]; static char g_time[4], g_self[0x20]; static bool g_day, g_night;
extern "C" bool __fastcall IsDay(void* time) { CHECK(time == g_time); return g_day; }
extern "C" bool __fastcall IsNight(void* time) { CHECK(time == g_time); return g_night; }
extern "C" void __fastcall Mix(void* self, void*, Text** from, Text** to, float mix, float time) { CHECK(self == g_self && time == 2000.0f && (mix == 0.0f || mix == 1.0f)); LogF("%s:%s=%g", (*from)->Chars, (*to)->Chars, mix); }
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_game")
#pragma comment(linker, "/alternatename:?IsDaySounds@CGameTimeManager@@QBE_NXZ=@IsDay@4")
#pragma comment(linker, "/alternatename:?IsNightSounds@CGameTimeManager@@QBE_NXZ=@IsNight@4")
#pragma comment(linker, "/alternatename:?MixAtmos@CAtmosProcess@@QAEXABVCCharString@@0MM@Z=@Mix@24")
int main()
{
    g_game[0] = g_game; g_game[9] = g_world; g_world[7] = g_time;
    for (int k = 0; k < 192; ++k) {
        bool muted = (k & 1) != 0; g_day = (k & 2) != 0; g_night = (k & 4) != 0; int others = k >> 3 & 1; long state = (k >> 4) % 3, count = (k >> 4) / 3; SetThemes(count, others);
        memset(g_self, 0x5A, sizeof g_self); At<long>(g_self, 0) = state; At<bool>(g_self, 9) = muted; long next = muted ? state : state != 1 && g_day ? 1 : state != 2 && g_night ? 2 : state; bool runs = !muted && (state != 1 && g_day || state != 2 && g_night);
        char want[400] = ""; if (runs) for (long i = 1; i < count; ++i) { sprintf(want + strlen(want), next == 1 ? "T%d:DAY=1 T%d:NIGHT=0 " : "T%d:NIGHT=1 T%d:DAY=0 ", i, i); if (!others) sprintf(want + strlen(want), "gone%d ", i); }
        Function(g_self); EXPECT(want); CHECK(ThemesFree()); CHECK(At<long>(g_self, 0) == next && At<bool>(g_self, 9) == muted);
    }
    printf(g_fails ? "006b1a20_TEST FAIL\n" : "006b1a20_TEST PASS\n");
    return g_fails ? 1 : 0;
}
