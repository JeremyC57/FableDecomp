// Behaviour test for 0x00820AB0, CMap::UpdateScriptedMapBrushes. It links the row's object, its copy of STLport's __copy included.
// Each update area counts down by one frame. An area whose time falls below 0 goes, the ones behind it move up in order, and the one that took its place is not left out. The others are
// applied with (creation time - time left) / creation time. Every area is looked up by its own name, expired or not. The operator= and the destructor of the names are stubs that move and clear a letter.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Update@4=?UpdateScriptedMapBrushes@CMap@@IAEXXZ")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@StringAssign@12")
#pragma comment(linker, "/alternatename:?ApplyScriptedMapBrushUpdate@CMap@@IAEXMABVCScriptedMapBrush@@@Z=@Apply@16")
#pragma comment(linker, "/alternatename:?GetScriptedMapBrush@CMap@@QAEAAVCScriptedMapBrush@@ABVCCharString@@@Z=@GetBrush@12")

extern "C" void __fastcall Update(void* map);

struct Area { float Time; long Name; };
extern "C" long g_fps = 4; static Area g_areas[6]; static unsigned long g_map[8]; static float g_brushes[256][0x54 / 4]; static bool g_bad; static char g_log[80]; static int g_n, g_destroyed;
static void Log(char c) { if (g_n < 79) g_log[g_n++] = c; g_log[g_n] = 0; }
extern "C" void* __fastcall GetBrush(void* map, int, const long* name) { if (map != g_map) g_bad = true; Log((char)*name); return g_brushes[*name & 255]; }
extern "C" void __fastcall Apply(void* map, int, float amount, const void* brush) { if (map != g_map) g_bad = true; Log((char)(((float (*)[0x54 / 4])brush) - g_brushes)); Log((char)('0' + (int)(amount * 8.0f + 0.5f))); }
extern "C" void __fastcall StringDestructor(long* name) { ++g_destroyed; *name = '-'; }
extern "C" const void* __fastcall StringAssign(long* to, int, const long* from) { *to = *from; return to; }

static void Run(const char* what, const char* names, const float* times, const char* log, const char* left, int destroyed)
{
    int i, count = (int)std::strlen(names); for (i = 0; i < count; ++i) { g_areas[i].Time = times[i]; g_areas[i].Name = names[i]; g_brushes[(int)names[i]][0x4c / 4] = 2.0f; }
    g_map[4] = (unsigned long)g_areas; g_map[5] = (unsigned long)(g_areas + count); g_map[6] = (unsigned long)(g_areas + 6); g_n = 0; g_log[0] = 0; g_destroyed = 0;
    Update(g_map); char now[8]; int rest = (int)((Area*)g_map[5] - g_areas); for (i = 0; i < rest && i < 7; ++i) now[i] = (char)g_areas[i].Name; now[i] = 0;
    if (std::strcmp(g_log, log) || std::strcmp(now, left) || g_destroyed != destroyed || g_map[4] != (unsigned long)g_areas) { std::printf("%s: %s left %s destroyed %d, expected %s left %s destroyed %d\n", what, g_log, now, g_destroyed, log, left, destroyed); g_bad = true; }
}

int main()   // four frames a second: 0.25 less for each; a creation time of 2 seconds, progress in eighths
{
    static const float live[] = { 2.0f, 1.0f, 0.5f }, first[] = { 0.1f, 1.0f, 0.5f }, two[] = { 1.0f, 0.2f, 0.0f, 0.75f }, last[] = { 1.0f, 0.1f }, edge[] = { 0.25f }, gone[] = { 0.0f, 0.0f };
    Run("none expired", "ABC", live, "AA1BB5CC7", "ABC", 0); Run("the first expires", "ABC", first, "ABB5CC7", "BC", 1); Run("two in a row expire", "ABCD", two, "AA5BCDD6", "AD", 2);
    Run("the last expires", "AB", last, "AA5B", "A", 1); Run("0 is not expired", "A", edge, "AA8", "A", 0); Run("all expire", "AB", gone, "AB", "", 2); Run("no area", "", live, "", "", 0);
    static const float once[] = { 1.0f }; Run("time", "A", once, "AA5", "A", 0); if (g_areas[0].Time != 0.75f) { std::printf("time left %f\n", g_areas[0].Time); g_bad = true; }
    if (g_bad) { std::printf("00820ab0_TEST FAIL\n"); return 1; }
    std::printf("00820ab0_TEST PASS\n"); return 0;
}
