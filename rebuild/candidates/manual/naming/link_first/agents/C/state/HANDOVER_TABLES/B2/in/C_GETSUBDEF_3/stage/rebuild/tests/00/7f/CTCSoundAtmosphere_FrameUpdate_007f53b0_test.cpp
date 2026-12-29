// Behaviour test for 0x007F53B0: CTCSoundAtmosphere::FrameUpdate() -- for each atmosphere of the component, every sound theme that has it gets the gain of this moment
// No sound manager, no atmosphere process, 0 to 2 atmospheres, 0 to 3 themes that have both, one or none of them, a gain of -1 (leave alone), 0 and a half.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@J@std@@@1@ABVCCharString@@@Z=_Unused")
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
#pragma comment(linker, "/alternatename:@Function@4=?FrameUpdate@CTCSoundAtmosphere@@UAEXXZ")
extern "C" { void* g_sound; long g_fps; } static void* g_table2[32]; static char g_self[0x20], g_def[0x40], g_atmos[4]; static void* g_world[16]; static Text* g_names[2]; static char g_header[0x20], g_node[0x20]; static int g_groups; static float g_gain[2];
static const char* const g_texts[2] = { "wind", "birds" };
extern "C" void* __fastcall CopyString(Text** self, void*, Text** other) { NewText(self, (*other)->Chars); return self; }
extern "C" void* __fastcall GetWorld(const void* self) { CHECK(self == g_self); return g_world; }
static int Which(Text** name) { for (int i = 0; i < 2; ++i) if (!strcmp((*name)->Chars, g_texts[i])) return i; CHECK(!"a name of the list"); return 0; }
static void* Find(void* tree, Text** name) { int t = ((char*)tree - g_theme[0]) / 0x80; CHECK(tree == g_theme[t] + 0x54); return g_groups >> (t * 2 + Which(name)) & 1 ? g_node : g_header; }
static float __fastcall GetGain(void* self, void*, Text** name) { CHECK(self == g_self); return g_gain[Which(name)]; }
extern "C" void __fastcall Mix(void* self, void*, Text** from, Text** to, float mix, float time) { CHECK(self == g_atmos && time == 0.0f); LogF("%s:%s=%g", (*from)->Chars, (*to)->Chars, mix); }
#pragma comment(linker, "/alternatename:?PSoundManager@@3PAVCASoundManager@@A=_g_sound")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
// the search of the tree is defined in C++: /alternatename does not bind this name
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
 #include "stlport/fable_map.h"
class CCharString; typedef std::pair<const CCharString, long> Group; typedef std::_Rb_tree<CCharString, Group, std::_Select1st<Group>, std::less<CCharString>, std::allocator<Group> > Groups;
template<> template<> std::_Rb_tree_node<Group>* Groups::_M_find<CCharString>(const CCharString& key) const { return (std::_Rb_tree_node<Group>*)Find((void*)this, (Text**)&key); }
#pragma comment(linker, "/alternatename:?MixAtmos@CAtmosProcess@@QAEXABVCCharString@@0MM@Z=@Mix@24")
int main()
{
    int i; for (i = 0; i < 32; ++i) g_table2[i] = (void*)Wrong; g_table2[28] = (void*)GetGain; static const float gains[4] = { -1.0f, 0.0f, 0.5f, 1.0f }; g_fps = 30; Text texts[2]; for (i = 0; i < 2; ++i) { texts[i].Chars = g_texts[i]; texts[i].Length = strlen(g_texts[i]); g_names[i] = &texts[i]; }
    for (int k = 0; k < 1536; ++k) {
        bool sound = k % 7 != 0, atmos = k % 5 != 0; int others = k >> 1 & 1, names = k % 3; long count = k >> 2 & 3; g_groups = (k >> 4 & 63) << 2; g_gain[0] = gains[k >> 5 & 3]; g_gain[1] = gains[k >> 8 & 3]; SetThemes(count, others); g_sound = sound ? g_table2 : 0; g_world[9] = atmos ? g_atmos : 0;
        for (i = 0; i < 4; ++i) At<void*>(g_theme[i], 0x54) = g_header; memset(g_self, 0, sizeof g_self); At<void*>(g_self, 0) = g_table2; At<float>(g_self, 0xC) = 5.0f; At<void*>(g_self, 0x10) = g_def; At<Text**>(g_def, 0x28) = g_names; At<Text**>(g_def, 0x2C) = g_names + names;
        char want[600] = ""; if (sound && atmos) for (int n = 0; n < names; ++n) for (long t = 1; t < count; ++t) { if ((g_groups >> (t * 2 + n) & 1) && g_gain[n] != -1.0f) sprintf(want + strlen(want), "T%d:%s=%g ", t, g_texts[n], g_gain[n]); if (!others) sprintf(want + strlen(want), "gone%d ", t); }
        Function(g_self); EXPECT(want); CHECK(ThemesFree()); CHECK(fabs(At<float>(g_self, 0xC) - (5.0 - 1.0 / 30)) < 1e-6);
    }
    printf(g_fails ? "007f53b0_TEST FAIL\n" : "007f53b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
