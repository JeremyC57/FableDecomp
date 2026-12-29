// Behaviour test for 0x006B1F30: CAtmosProcess::UpdateInsideBuildings() -- the reverb of the region or of the building round the camera; when the camera goes in or out, the sounds are faded over and the themes looked up
// Every fourth frame and others, below zero too, a region with and without a definition, a building round the camera, one beside it, none, a thing that is no building; in and out before.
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
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); *self = 0; --g_strings; }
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

static int g_freed; extern "C" void __cdecl free(void* block) { if (block) ++g_freed; }            // the test gives nothing back itself: these are the storages of the row's list of buildings
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?UpdateInsideBuildings@CAtmosProcess@@AAEXXZ")
extern "C" { void* g_game[16]; void* g_soundPointer; long g_layers = 1; long g_layerInfo[4]; unsigned long g_scanned, g_search, g_lookups; }
static void* g_worldTable[16]; static void* g_world[16]; static char g_worldMap[4], g_region[0x40], g_def[0x90]; static void* g_defTable[4]; static void* g_cameraTable[2]; static void* g_camera[1]; static void* g_soundTable[48]; static char g_globalDef[0x140];
static void* g_sound; static char g_self[0x20], g_tools[0x20], g_map[0x40], g_who[3][0x60], g_things[3][0x100]; static long g_level[5]; static void* g_cells[3]; static void* g_cell; static void* g_nodes[4][4]; static void* g_maps[1]; static long g_frame; static bool g_in[3];
static void* __fastcall GetWorldMap(void* world) { CHECK(world == g_world); return g_worldMap; }
extern "C" long __fastcall GetLoaded(void* map) { CHECK(map == g_worldMap); return 17; }
extern "C" void* __fastcall GetRegion(void* map, void*, long region) { CHECK(map == g_worldMap && region == 17); return g_region; }
extern "C" long __fastcall GetFrame() { return g_frame; }
static float* __fastcall GetCamera(void* camera, void*, float* result, float interpolation) { CHECK(camera == g_camera && interpolation == 1.0f); memset(result, 0, 0x38); result[0] = 10.7f; result[1] = -20.2f; result[2] = 3.5f; return result; }
extern "C" void __fastcall GetMaps(void* tools, void*, long* area, void** maps) { CHECK(tools == g_tools && (char*)maps == g_tools + 0xC); CHECK(area[0] == 7 && area[1] == -23 && area[2] == 13 && area[3] == -17); maps[0] = g_maps; maps[1] = g_maps + 1; maps[2] = g_maps + 1; }
extern "C" long* __fastcall Clip(void* tools, void*, long* result, void* map, long* area) { CHECK(tools == g_tools && map == g_map && area[0] == 7); result[0] = result[1] = 0; result[2] = result[3] = 1; return result; }
extern "C" bool __fastcall IsInside(void* building, void*, float* p) { int i = ((char*)building - g_things[0]) / 0x100; CHECK(i != 2 && p[0] == 10.7f && p[1] == -20.2f && p[2] == 3.5f); return g_in[i]; }
extern "C" void __fastcall GetReverb(void* building, void*, long* type, float* level) { CHECK(g_in[((char*)building - g_things[0]) / 0x100]); *type = 7; *level = 0.75f; }
static void __fastcall SetFader(void* self, void*, unsigned long group, float gain, float time) { CHECK(self == &g_sound && time == 1000.0f); LogF("%x=%g", group, gain); }
static void __fastcall DeleteDef(void* d) { CHECK(d == g_def); Log("def-gone"); }
extern "C" void __fastcall Apply(void* self) { CHECK(self == g_self); LogF("apply%d/%g", At<long>(self, 0x18), At<float>(self, 0x1C)); }
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_game")
#pragma comment(linker, "/alternatename:?PSoundManager@@3PAVCASoundManager@@A=_g_soundPointer")
#pragma comment(linker, "/alternatename:?MaxLayers@NThingMap@@3JA=_g_layers")
#pragma comment(linker, "/alternatename:?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B=_g_layerInfo")
#pragma comment(linker, "/alternatename:?NoThingsScanned@CThingSearchTools@@2KA=_g_scanned")
#pragma comment(linker, "/alternatename:?SearchID@CThingSearchTools@@2KA=_g_search")
#pragma comment(linker, "/alternatename:?NoLookups@CThingSearchTools@@2KA=_g_lookups")
#pragma comment(linker, "/alternatename:?GetLoadedRegion@CWorldMap@@QBEJXZ=@GetLoaded@4")
#pragma comment(linker, "/alternatename:?GetRegion@CWorldMap@@QAEAAVCRegion@@J@Z=@GetRegion@12")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?GetAllThingMapsInArea@CThingSearchTools@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z=@GetMaps@16")
#pragma comment(linker, "/alternatename:?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools@@IBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z=@Clip@20")
#pragma comment(linker, "/alternatename:?IsPointInside@CThingBuilding@@QBE_NABVC3DVector@@@Z=@IsInside@12")
#pragma comment(linker, "/alternatename:?GetReverbSettings@CThingBuilding@@QBEXAAW4EReverbEnvironmentType@@AAM@Z=@GetReverb@16")
#pragma comment(linker, "/alternatename:?ApplyReverbSettings@CAtmosProcess@@AAEXXZ=@Apply@4")
int main()
{
    int i; for (i = 0; i < 16; ++i) g_worldTable[i] = (void*)Wrong; g_worldTable[12] = (void*)GetWorldMap; for (i = 0; i < 48; ++i) g_soundTable[i] = (void*)Wrong; g_soundTable[46] = (void*)SetFader; g_sound = g_soundTable; g_soundPointer = &g_sound;
    g_game[0] = g_game; g_game[9] = g_world; g_world[0] = g_worldTable; g_world[8] = g_tools; g_world[13] = g_camera; g_camera[0] = g_cameraTable; g_cameraTable[0] = (void*)Wrong; g_cameraTable[1] = (void*)GetCamera; g_defTable[0] = (void*)Wrong; g_defTable[1] = (void*)DeleteDef;
    g_manager[0xD0 / 4] = g_globalDef; At<float>(g_globalDef, 0x138) = 0.3f; g_level[1] = g_level[2] = 1; At<void*>(g_map, 4) = g_level; At<void*>(g_map, 0x14) = g_cells; g_cells[0] = &g_cell; g_maps[0] = g_map; memset(g_things[0], 0xFF, 0x100); memset(g_things[1], 0xFF, 0x100);
    for (int k = 0; k < 1024; ++k) {
        bool hasDef = (k & 1) != 0; int others = k >> 1 & 1, defOthers = k >> 2 & 1; long was = k >> 3 & 1; int first = k >> 4 & 3; bool second = (k & 64) != 0; long count = k >> 7 & 3; bool same = (k & 512) != 0; g_frame = k % 5 == 0 ? k * 4 : k * 4 + 1 + k % 3; if (k % 7 < 3) g_frame = -g_frame; g_freed = 0; SetThemes(count, others);
        g_in[0] = first == 1; g_in[1] = second; int n = 0; if (first == 2) g_nodes[n++][0] = g_who[2]; g_nodes[n++][0] = g_who[0]; g_nodes[n++][0] = g_who[0]; g_nodes[n++][0] = g_who[1]; for (i = 0; i < n; ++i) g_nodes[i][1] = i + 1 < n ? g_nodes[i + 1] : 0; g_cell = first == 3 ? 0 : g_nodes[0];
        g_search = 5; for (i = 0; i < 3; ++i) { At<void*>(g_who[i], 4) = g_things[i]; At<unsigned long>(g_who[i], 0x4C) = 5; } At<void*>(g_region, 0x24) = hasDef ? g_def : 0; At<void*>(g_def, 0) = g_defTable; At<long>(g_def, 4) = defOthers; At<long>(g_def, 0x7C) = same ? 3 : 4; At<float>(g_def, 0x80) = same ? 0.5f : 0.25f;
        memset(g_self, 0x5A, sizeof g_self); At<long>(g_self, 0x14) = was; At<long>(g_self, 0x18) = 3; At<float>(g_self, 0x1C) = 0.5f;
        long type = hasDef && !same ? 4 : 3; float level = hasDef && !same ? 0.25f : 0.5f; bool checked = g_frame % 4 == 0; long inside = was; if (checked) { inside = first != 3 && (g_in[0] || g_in[1]); if (inside) { type = 7; level = 0.75f; } }
        char want[400] = ""; if (inside != was) { strcpy(want, inside ? "800=1 1000=0 2000=1 4000=0.3 " : "1000=1 800=0 4000=1 2000=0.3 "); if (!others) for (long t = 1; t < count; ++t) sprintf(want + strlen(want), "gone%d ", t); }
        bool sets = checked && (type != 3 || level != 0.5f); if (sets) sprintf(want + strlen(want), "apply%d/%g ", type, level); if (hasDef && !defOthers) strcat(want, "def-gone ");
        Function(g_self); EXPECT(want); CHECK(ThemesFree()); CHECK(At<long>(g_self, 0x14) == inside && At<long>(g_self, 0x18) == (sets ? type : 3) && At<float>(g_self, 0x1C) == (sets ? level : 0.5f) && At<long>(g_def, 4) == defOthers);
        CHECK(!checked || At<void*>(g_tools, 0xC) == At<void*>(g_tools, 0x10) && g_search == 6); CHECK(g_freed == (checked && first != 3 ? 2 : 0));            // two buildings: the storage for one, then that for two
    }
    printf(g_fails ? "006b1f30_TEST FAIL\n" : "006b1f30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
