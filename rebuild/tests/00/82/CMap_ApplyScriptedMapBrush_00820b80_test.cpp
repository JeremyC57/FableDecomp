// Behaviour test for 0x00820B80, CMap::ApplyScriptedMapBrush(const CCharString&, bool). It links the row's object, its copy of vector::_M_insert_overflow included.
// The brush is looked up and queued with its creation time and its own name, with room in the vector and without. Not over time, or when the creation time is no longer than a frame, it is
// applied wholly at once, after the queueing, and the time left of the new entry becomes 0. The entries before it stay.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ApplyBrush@16=?ApplyScriptedMapBrush@CMap@@QAEXABVCCharString@@_N@Z")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?ApplyScriptedMapBrushUpdate@CMap@@IAEXMABVCScriptedMapBrush@@@Z=@Apply@16")
#pragma comment(linker, "/alternatename:?GetName@CScriptedMapBrush@@QBEABVCCharString@@XZ=@GetName@4")
#pragma comment(linker, "/alternatename:?GetGameArea@CScriptedMapBrush@@QBEABVC2DBoxI@@XZ=@GetGameArea@4")
#pragma comment(linker, "/alternatename:?GetScriptedMapBrush@CMap@@QAEAAVCScriptedMapBrush@@ABVCCharString@@@Z=@GetBrush@12")

extern "C" void __fastcall ApplyBrush(void* map, int, const long* name, bool over_time);

struct Area { float Time; long Name; };
extern "C" long g_fps = 4; static unsigned long g_map[8]; static float g_brush[0x54 / 4]; static long g_name; static bool g_bad; static int g_strings, g_applied;
static Area* Last() { return (Area*)g_map[5] - 1; }
static void Check(bool good, const char* what) { if (!good) { std::printf("wrong: %s\n", what); g_bad = true; } }
extern "C" void* __fastcall GetBrush(void* map, int, const long* name) { Check(map == g_map && name == &g_name, "GetScriptedMapBrush"); return g_brush; }
extern "C" const void* __fastcall GetName(const float* brush) { Check(brush == g_brush, "GetName"); return brush + 0x48 / 4; }
extern "C" const void* __fastcall GetGameArea(const float* brush) { Check(brush == g_brush, "GetGameArea"); return brush + 0x38 / 4; }
extern "C" void* __fastcall StringCopy(long* to, int, const long* from) { ++g_strings; *to = *from; return to; }
extern "C" void __fastcall StringDestructor(long* name) { --g_strings; *name = 0; }
extern "C" void __fastcall Apply(void* map, int, float amount, const void* brush) { ++g_applied; Check(map == g_map && amount == 1.0f && brush == g_brush, "ApplyScriptedMapBrushUpdate"); Check(Last()->Name == 'B' && Last()->Time == g_brush[0x4c / 4], "queued first"); }

static void Run(const char* what, int count, int room, float creation, bool over_time, bool applied)
{
    Area* areas = (Area*)std::malloc((count + room) * sizeof(Area) + 1); int i; for (i = 0; i < count; ++i) { areas[i].Time = (float)(i + 1); areas[i].Name = 'a' + i; }
    g_map[4] = (unsigned long)areas; g_map[5] = (unsigned long)(areas + count); g_map[6] = (unsigned long)(areas + count + room); g_brush[0x4c / 4] = creation; *(long*)&g_brush[0x48 / 4] = 'B'; g_name = 'n'; g_strings = count; g_applied = 0;
    ApplyBrush(g_map, 0, &g_name, over_time); Area* now = (Area*)g_map[4]; std::printf("%s\n", what);
    Check((Area*)g_map[5] - now == count + 1 && g_map[6] >= g_map[5], "length"); Check(g_applied == (applied ? 1 : 0), "applied"); Check(g_strings == count + 1, "strings alive"); Check(!room || now == areas, "same block");
    for (i = 0; i < count; ++i) Check(now[i].Time == (float)(i + 1) && now[i].Name == 'a' + i, "entries before"); Check(Last()->Name == 'B' && Last()->Time == (applied ? 0.0f : creation), "new entry"); std::free(now);
}

int main()   // four frames a second: a frame is 0.25
{
    Run("over time, room", 2, 1, 2.0f, true, false); Run("over time, full", 3, 0, 2.0f, true, false); Run("at once", 1, 2, 2.0f, false, true); Run("at once, full", 2, 0, 2.0f, false, true);
    Run("one frame", 0, 1, 0.25f, true, true); Run("less than a frame", 0, 0, 0.1f, true, true); Run("just more than a frame", 1, 1, 0.26f, true, false);
    if (g_bad) { std::printf("00820b80_TEST FAIL\n"); return 1; }
    std::printf("00820b80_TEST PASS\n"); return 0;
}
