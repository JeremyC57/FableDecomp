// Behaviour test for 0x008203A0, CMap::ApplyScriptedMapBrushUpdate. It links the row's object, its copies of SetEngineThemeAtIncludingExtraCells and SetSizeZAt included.
// The area of the brush, without its first row and column, is written; no other cell changes. With amount 1 (to 0.0001) the cells get the brush's height, held in 0 .. 2048 - 0.0001, its three themes as
// numbers of the palette and its two blends, and then things are added, moved and removed. Below 1 only heights change: with d the distance from the middle over that of the corner and
// w = (1 - d)^2 * amount^4 + amount^4, at most 1, the new height is brush * w + old * (1 - w). In both cases the world map hears of the area, in world coordinates.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ApplyUpdate@16=?ApplyScriptedMapBrushUpdate@CMap@@IAEXMABVCScriptedMapBrush@@@Z")
#pragma comment(linker, "/alternatename:?g_maxSize_012724c0@@3MB=_g_largest")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_small")
#pragma comment(linker, "/alternatename:?AddThemeDefIndexToPalette@CMap@@IAEEK@Z=@AddTheme@12")
#pragma comment(linker, "/alternatename:?GetThemeBlend@CScriptedMapBrush@@QBEEJJK@Z=@GetBlend@20")
#pragma comment(linker, "/alternatename:?GetTheme@CScriptedMapBrush@@QBEKJJK@Z=@GetTheme@20")
#pragma comment(linker, "/alternatename:?ConvertLocalMapAreaToWorldArea@CWorldMap@@QBE?AVC2DBoxI@@JABV2@@Z=@Convert@20")
#pragma comment(linker, "/alternatename:?GetGameHeight@CScriptedMapBrush@@QBEMJJ@Z=@GetHeight@16")
#pragma comment(linker, "/alternatename:?GetGameArea@CScriptedMapBrush@@QBEABVC2DBoxI@@XZ=@GetGameArea@4")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
#include <cmath>
extern "C" void __fastcall ApplyUpdate(void* map, int, float amount, const void* brush);

struct Cell { float Height; unsigned char Theme[3], Blend[2], Rest[3]; }; struct Box { long L, T, R, B; };
enum { SX = 12, SY = 10 }; static Cell g_cells[(SX + 1) * (SY + 1)]; static unsigned long g_heights[0x214 / 4], g_map[0x1d40 / 4], g_world[4], g_worldMap[4], g_brush[0x54 / 4]; static Box g_area; static bool g_bad; static char g_log[40]; static int g_n;
extern "C" float g_largest = 2048.0f, g_small = 1e-4f;
static void Check(bool good, const char* what) { if (!good) { if (!g_bad) std::printf("wrong: %s\n", what); g_bad = true; } } static void Log(char c) { if (g_n < 39) g_log[g_n++] = c; g_log[g_n] = 0; }
static float Height(long x, long y) { return x == 4 && y == 3 ? -5.0f : x == 5 && y == 5 ? 3000.0f : (float)(100 + 10 * x + y); }
static unsigned long Theme(long x, long y, unsigned long layer) { return (x + 2 * y + layer) % 4; }
extern "C" unsigned char __fastcall AddTheme(void* map, int, unsigned long theme) { Check(map == g_map && theme != 0, "AddThemeDefIndexToPalette"); return (unsigned char)(theme * 16); }
extern "C" unsigned long __fastcall GetTheme(const void* brush, int, long x, long y, unsigned long layer) { Check(brush == g_brush && layer < 3, "GetTheme"); return Theme(x, y, layer); }
extern "C" unsigned char __fastcall GetBlend(const void* brush, int, long x, long y, unsigned long layer) { Check(brush == g_brush && layer < 2, "GetThemeBlend"); return (unsigned char)(x * 10 + y + 100 * layer); }
extern "C" float __fastcall GetHeight(const void* brush, int, long x, long y) { Check(brush == g_brush, "GetGameHeight"); return Height(x, y); }
extern "C" const Box* __fastcall GetGameArea(const void* brush) { Check(brush == g_brush, "GetGameArea"); return &g_area; }
extern "C" Box* __fastcall Convert(const void* map, int, Box* out, long number, const Box* area) { Check(map == g_worldMap && number == 5 && area == &g_area, "ConvertLocalMapAreaToWorldArea"); Log('c'); Box b = { area->L + 1000, area->T + 2000, area->R + 1000, area->B + 2000 }; *out = b; return out; }
static void __fastcall Add(void* map, int, const void* brush) { Check(map == g_map && brush == g_brush, "ScriptedMapBrushAddThings"); Log('a'); }
static void __fastcall Remove(void* map, int, const void* brush) { Check(map == g_map && brush == g_brush, "ScriptedMapBrushRemoveThings"); Log('r'); }
static void __fastcall Move(void* map, int, const void* brush) { Check(map == g_map && brush == g_brush, "ScriptedMapBrushMoveThings"); Log('m'); }
static void* __fastcall World(void* world) { Check(world == g_world, "GetWorldMap"); return g_worldMap; }
static long __fastcall MapNumber(const void* map, int, const long* pos) { Check(map == g_worldMap && pos == (long*)g_map + 0x1d24 / 4, "GetMapNumberAt"); Log('n'); return 5; }
static void __fastcall Changed(void* map, int, const Box* area) { Check(map == g_worldMap && area->L == g_area.L + 1000 && area->T == g_area.T + 2000 && area->R == g_area.R + 1000 && area->B == g_area.B + 2000, "HeightAreaChanged"); Log('h'); }

static void Run(const char* what, float amount, bool whole, const char* log)
{
    static void* mapTable[14]; static void* worldTable[14]; static void* worldMapTable[30]; int i; for (i = 0; i < 14; ++i) mapTable[i] = worldTable[i] = (void*)&Unexpected; for (i = 0; i < 30; ++i) worldMapTable[i] = (void*)&Unexpected;
    mapTable[10] = (void*)&Add; mapTable[11] = (void*)&Remove; mapTable[12] = (void*)&Move; worldTable[12] = worldTable[13] = (void*)&World; worldMapTable[17] = (void*)&MapNumber; worldMapTable[28] = (void*)&Changed;
    g_map[0] = (unsigned long)mapTable; g_world[0] = (unsigned long)worldTable; g_worldMap[0] = (unsigned long)worldMapTable; g_map[8] = (unsigned long)g_world; g_map[0x1a7c / 4] = (unsigned long)g_heights;
    g_heights[4] = (unsigned long)g_cells; g_heights[0x204 / 4] = SX; g_heights[0x208 / 4] = SY; g_n = 0; g_log[0] = 0; long x, y;
    for (i = 0; i < (SX + 1) * (SY + 1); ++i) { std::memset(&g_cells[i], 0x5a, sizeof(Cell)); g_cells[i].Height = (float)(i + 1); }
    ApplyUpdate(g_map, 0, amount, g_brush);
    long left = g_area.L + 1, top = g_area.T + 1; double cx = g_area.R - (g_area.R - left) / 2, cy = g_area.B - (g_area.B - top) / 2, corner = std::sqrt((cx - g_area.R) * (cx - g_area.R) + (cy - g_area.B) * (cy - g_area.B));
    for (y = 0; y <= SY; ++y) for (x = 0; x <= SX; ++x) {
        Cell& cell = g_cells[(SY - y) * (SX + 1) + x]; Cell e; std::memset(&e, 0x5a, sizeof e); double old = (SY - y) * (SX + 1) + x + 1, h = old; bool inside = x >= left && x < g_area.R && y >= top && y < g_area.B;
        if (inside && whole) { h = Height(x, y); for (i = 0; i < 3; ++i) e.Theme[i] = (unsigned char)(Theme(x, y, i) * 16); for (i = 0; i < 2; ++i) e.Blend[i] = (unsigned char)(x * 10 + y + 100 * i); }
        else if (inside) { double d = std::sqrt((x - cx) * (x - cx) + (y - cy) * (y - cy)) / corner, a4 = (double)amount * amount * amount * amount, w = (1 - d) * (1 - d) * a4 + a4; if (w > 1) w = 1; h = Height(x, y) * w + old * (1 - w); }
        if (inside) { if (h < 0) h = 0; if (h > 2048.0 - 1e-4) h = 2048.0 - 1e-4; }
        if (std::fabs(cell.Height - h) > 0.002 || std::memcmp(cell.Theme, e.Theme, 8)) { std::printf("%s: cell %ld %ld height %f, expected %f, bytes %02x %02x %02x %02x %02x\n", what, x, y, cell.Height, h, cell.Theme[0], cell.Theme[1], cell.Theme[2], cell.Blend[0], cell.Blend[1]); g_bad = true; return; }
    }
    if (std::strcmp(g_log, log)) { std::printf("%s: %s, expected %s\n", what, g_log, log); g_bad = true; }
}

int main()
{
    Box a = { 2, 1, 9, 8 }; g_area = a; Run("whole", 1.0f, true, "amrnch"); Run("nearly 1 is whole", 0.99995f, true, "amrnch"); Run("half", 0.5f, false, "nch"); Run("nearly all", 0.95f, false, "nch"); Run("nothing yet", 0.0f, false, "nch");
    Box b = { 0, 0, 12, 10 }; g_area = b; Run("large, whole", 1.0f, true, "amrnch"); Run("large, part", 0.8f, false, "nch");
    if (g_bad) { std::printf("008203a0_TEST FAIL\n"); return 1; }
    std::printf("008203a0_TEST PASS\n"); return 0;
}
