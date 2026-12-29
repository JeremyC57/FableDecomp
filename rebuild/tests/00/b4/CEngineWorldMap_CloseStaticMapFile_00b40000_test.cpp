// Behaviour test for 0x00B40000 CEngineWorldMap::CloseStaticMapFile(), linked with the object of the row.
// a static map that is open is closed in every engine map but the first, in the water renderer and in the bank file, in this order;
// then the open state and the build state are cleared. Tried: closed, no map list, one map, holes in the list, no water renderer.
// The row's function and its callees are bound by their decorated names; the callees stand here and write down their calls.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>

static int g_bad = 0; static char g_log[8192]; static int g_logLength = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void ClearLog() { g_logLength = 0; g_log[0] = 0; }
static void Log(const char* format, ...)
{
    va_list list; va_start(list, format);
    if (g_logLength < 7900) g_logLength += vsprintf(g_log + g_logLength, format, list);
    va_end(list);
}
static void CheckLog(const char* expected, int line)
{
    if (std::strcmp(g_log, expected) != 0) { ++g_bad; std::printf("line %d: calls\n  are  %s\n  want %s\n", line, g_log, expected); }
    ClearLog();
}
#define CHECKLOG(s) CheckLog(s, __LINE__)
template <class T> static T& At(void* block, int offset) { return *(T*)((char*)block + offset); }

#pragma comment(linker, "/alternatename:@CloseStaticMapFile@4=?CloseStaticMapFile@CEngineWorldMap@@QAEXXZ")
#pragma comment(linker, "/alternatename:?CloseStaticMap@CEngineMap@@QAEXXZ=@CloseMap@4")
#pragma comment(linker, "/alternatename:?CloseStaticMap@CEngineWaterRenderer@@QAEXXZ=@CloseWater@4")
#pragma comment(linker, "/alternatename:?GPWaterRenderer@NEngineInternal@@3PAVCEngineWaterRenderer@@A=_g_water")
extern "C" void __fastcall CloseStaticMapFile(void* self);
static char g_maps[4]; static char g_waterData[4]; static char g_world[0x1C0]; extern "C" { void* g_water = 0; }
extern "C" void __fastcall CloseMap(void* self) { CHECK((char*)self >= g_maps && (char*)self < g_maps + 4); Log("map%d ", (int)((char*)self - g_maps)); }
extern "C" void __fastcall CloseWater(void* self) { CHECK(self == g_waterData); Log("water "); }
static void __fastcall CloseFile(void* self) { CHECK(self == g_world + 0x34); Log("file%d:%d ", At<int>(g_world, 0x1A8), At<int>(g_world, 0x1B0)); }
static void __fastcall OtherSlot(void*) { CHECK(!"another virtual function"); }
static void (__fastcall* g_table[7])(void*) = { OtherSlot, OtherSlot, OtherSlot, OtherSlot, OtherSlot, CloseFile, OtherSlot };
static void Run(int state, int count, unsigned present, bool water, const char* expected)
{
    void* list[5]; char before[0x1C0]; int i;
    std::memset(g_world, 0x5A, sizeof g_world); std::memset(list, 0x5A, sizeof list);
    for (i = 0; i < count; ++i) list[i] = (present >> i & 1) ? g_maps + i : 0;
    At<void*>(g_world, 0x20) = count ? list : 0; At<void*>(g_world, 0x24) = count ? list + count : 0; At<void*>(g_world, 0x28) = count ? list + 5 : 0;
    At<void*>(g_world, 0x34) = g_table; At<int>(g_world, 0x1A8) = state; At<int>(g_world, 0x1B0) = 3; g_water = water ? g_waterData : 0;
    std::memcpy(before, g_world, sizeof before); CloseStaticMapFile(g_world); CHECKLOG(expected);
    if (state) At<int>(before, 0x1A8) = At<int>(before, 0x1B0) = 0;
    CHECK(std::memcmp(before, g_world, sizeof before) == 0);
}
int main()
{
    Run(0, 4, 15, true, "");
    Run(1, 4, 15, true, "map1 map2 map3 water file1:3 ");
    Run(2, 4, 15, false, "map1 map2 map3 file2:3 ");
    Run(1, 4, 9, true, "map3 water file1:3 ");
    Run(1, 4, 6, true, "map1 map2 water file1:3 ");
    Run(1, 2, 3, true, "map1 water file1:3 ");
    Run(1, 1, 1, true, "water file1:3 ");
    Run(2, 0, 0, false, "file2:3 ");
    if (g_bad) { std::printf("00b40000 FAIL\n"); return 1; }
    std::printf("00b40000_TEST PASS\n");
    return 0;
}
