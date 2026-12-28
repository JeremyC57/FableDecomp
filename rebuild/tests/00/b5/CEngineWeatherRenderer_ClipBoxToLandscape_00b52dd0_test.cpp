// Behaviour test for 0x00B52DD0, CEngineWeatherRenderer::ClipBoxToLandscape. It links the row's object.
// Boxes inside one map, across the edge of two maps, across the corner of four maps, half off and wholly off the maps, above and below the ground; one low corner or
// one corner without data is enough to show a box. Then 24000 boxes in twelve arrangements of the maps against exact arithmetic, whole and broken positions.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ToGround@12=?ClipBoxToLandscape@CEngineWeatherRenderer@@ABE?AW4EWeatherBoxVisible@1@ABVC3DVector@@@Z")
#pragma comment(linker, "/alternatename:?ListInsert@CResource@@AAEXPAV1@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ListRemove@CResource@@AAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClipBox@CEngineCamera@@QBE_NABVCMatrix3x4@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?GetBoxBoundingSphereRadiusSquared@CEngineWeatherRenderer@@ABEMXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKABVC3DVector@@M@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKMMMM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:_malloc=_Unexpected")
#pragma comment(linker, "/alternatename:?Uninitialise@CGraphicFrameData@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?BeginLoading@CFrameData@CGraphicInfoFrame@@QAEXKK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?RenderRainBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ApplyVertexShader@CShaderRenderManager@@QAEXABVCVertexShader@@_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ApplyPixelShader@CShaderRenderManager@@QAEXABVCPixelShader@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?GetVolumeTexture@CGraphicInfo@@QBE_NPAPAVCVolumeTexture@@K@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B=_Unexpected")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?RenderSnowBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?GPEngineEnvironment@NEngineInternal@@3PAVCEngineEnvironment@@A=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" int __fastcall ToGround(const void* renderer, int, const float* pos);
static int g_bad;
static void Bad(const char* what, long a, long b) { if (g_bad++ < 12) std::printf("%s (%ld, %ld)\n", what, a, b); }
static bool Near(double a, double b, double limit) { double d = a > b ? a - b : b - a; double m = b < 0 ? -b : b; return d <= limit * (1.0 + m); }
static unsigned long g_seed = 1;
static long Next(long n) { g_seed = g_seed * 1103515245UL + 12345UL; return (long)((g_seed >> 16) & 0x7fff) % n; }

// Four maps on a 3 x 2 grid of 32 x 32 cells whose corner is world cell (64, 96): 1 | 2 | none over 3 | 4 | none.
class CEngineWorldMap; class CDefinitionManager; class CEngineLandscapeRenderer;
namespace NEngineInternal { CEngineWorldMap* GPEngineWorldMap; const CDefinitionManager* GPDefinitionManager; CEngineLandscapeRenderer* GPLandscapeRenderer; }
struct Cell { long Height256; long Theme[6]; unsigned char Blend[6]; };          // Height256: 256ths
struct Game {                                                                  // the object behind the map's draw interface, slots 0 to 9
    virtual void Slot0() const { Bad("slot 0", 0, 0); }
    virtual void Slot1() const { Bad("slot 1", 0, 0); }
    virtual void Slot2() const { Bad("slot 2", 0, 0); }
    virtual void Slot3() const { Bad("slot 3", 0, 0); }
    virtual void Slot4() const { Bad("slot 4", 0, 0); }
    virtual float BlockSizeZ(unsigned long x, unsigned long y, float scale) const { ++Heights; return (float)At((long)x, (long)y).Height256 / 256.0f * scale; }
    virtual long ThemeAt(long x, long y, long layer) const { ++Themes; Layer = layer; return At(x, y).Theme[layer]; }
    virtual unsigned char BlendAt(long x, long y, long layer) const { ++Blends; Layer = layer; return At(x, y).Blend[layer]; }
    virtual void Slot8() const { Bad("slot 8", 0, 0); }
    virtual void Slot9() const { Bad("slot 9", 0, 0); }
    const Cell& At(long x, long y) const { if (x < 0 || y < 0 || x >= Width || y >= Height) { Bad("cell off the map", x, y); return Cells[0][0]; } return Cells[y][x]; }
    long Width, Height; mutable long Heights, Themes, Blends, Layer; Cell Cells[33][33];
};
struct Map { void* Skip0[2]; Game* GameMap; unsigned char Skip1[0x50]; unsigned short Width, Height, WorldX, WorldY; unsigned char Skip2[0x3c]; };
struct World { void* Skip[3]; short* Grid; long ArrayWidth, ArrayHeight, OffsetX, OffsetY; Map** First; Map** Last; Map** End; };
struct Theme { unsigned char Skip[0x30]; long WaterType; float WaterHeight; };
static Game g_games[5]; static Map g_maps[5]; static Map* g_list[5]; static short g_grid[6]; static World g_world; static Theme g_themes[16];
static unsigned long g_renderer[0x500 / 4]; static unsigned long g_definitions[4]; static long g_lookups;
extern "C" long __fastcall ClassIndex(const void* self, int, long id) { if (self != g_definitions) Bad("definition manager", id, 0); ++g_lookups; return id > 0 ? id - 100 : 0; }

static void SetUp(int variant)
{
    static const short grid[6] = { 1, 2, 0, 3, 4, -1 };
    for (int i = 0; i < 6; ++i) g_grid[i] = grid[i];
    for (int m = 1; m < 5; ++m) {
        g_maps[m].GameMap = &g_games[m]; g_maps[m].Width = g_maps[m].Height = 32; g_maps[m].WorldX = (unsigned short)(m & 1 ? 64 : 96); g_maps[m].WorldY = (unsigned short)(m < 3 ? 96 : 128); g_list[m] = &g_maps[m];
    }
    g_list[0] = 0; g_maps[3].Width = 20; g_maps[3].Height = 16; g_maps[4].GameMap = 0;
    switch (variant) {
    case 1: g_grid[1] = 0; break;                 // no map to the right
    case 2: g_grid[1] = -1; break;
    case 3: g_list[2] = 0; break;                 // a number without a map
    case 4: g_maps[2].Width = 4; break;           // the map to the right does not reach the cell
    case 5: g_maps[2].Height = 5; break;
    case 6: g_maps[2].WorldX += 5; break;         // the cell lies left of it, above it
    case 7: g_maps[2].WorldY += 3; break;
    case 8: g_maps[2].GameMap = 0; break;
    case 9: g_maps[1].GameMap = 0; break;         // the map itself has no data
    case 10: g_maps[1].Width = 20; g_maps[1].Height = 16; break;
    case 11: g_maps[1].Width = 33; g_maps[1].Height = 33; g_grid[1] = g_grid[3] = g_grid[4] = 0; break;   // one cell more than its grid cells, on the shared edge
    }
    for (int m = 1; m < 5; ++m) { g_games[m].Width = g_maps[m].Width; g_games[m].Height = g_maps[m].Height; }
    g_world.Grid = g_grid; g_world.ArrayWidth = 3; g_world.ArrayHeight = 2; g_world.OffsetX = 64; g_world.OffsetY = 96; g_world.First = g_list; g_world.Last = g_world.End = g_list + 5;
    NEngineInternal::GPEngineWorldMap = (CEngineWorldMap*)&g_world; NEngineInternal::GPDefinitionManager = (CDefinitionManager*)g_definitions; NEngineInternal::GPLandscapeRenderer = (CEngineLandscapeRenderer*)g_renderer; g_renderer[0x4b8 / 4] = (unsigned long)g_themes;
}
static const int kVariants = 12;

// Where the value of cell (x, y) of a map comes from: the map itself, the map that holds the cell in the world, or the nearest cell of the map's edge.
struct Place { const Game* Holder; long X, Y; };
static bool Holds(const Map* map, long x, long y) { return map && map->GameMap && x >= 0 && y >= 0 && x < map->Width && y < map->Height; }
static const Map* Owner(long x, long y)
{
    x -= 64; y -= 96; if (x < 0 || y < 0 || x >= 96 || y >= 64) return 0;
    int number = g_grid[y / 32 * 3 + x / 32]; return number > 0 ? g_list[number] : 0;
}
static Place Find(const Map* map, long x, long y)
{
    Place p = { map->GameMap, x, y }; if (Holds(map, x, y)) return p;
    long wx = map->WorldX + x, wy = map->WorldY + y; const Map* other = Owner(wx, wy);
    if (other && Holds(other, wx - other->WorldX, wy - other->WorldY)) { p.Holder = other->GameMap; p.X = wx - other->WorldX; p.Y = wy - other->WorldY; return p; }
    p.X = x < 0 ? 0 : x >= map->Width ? map->Width - 1 : x; p.Y = y < 0 ? 0 : y >= map->Height ? map->Height - 1 : y; return p;
}
static double Snapped(long n) { long q = n >> 1; if ((n & 1) && (q & 1)) ++q; return q / 128.0; }      // 256ths to 128ths, a half to the even neighbour
static double GroundOf(const Map* map, long x, long y) { Place p = Find(map, x, y); return p.Holder ? Snapped(p.Holder->Cells[p.Y][p.X].Height256) : 0.0; }
static void Fill(long height_range, long wet_in_100)      // random cells; a dry cell has no theme or one without water
{
    for (int m = 1; m < 5; ++m) for (int y = 0; y < 33; ++y) for (int x = 0; x < 33; ++x) {
        Cell& c = g_games[m].Cells[y][x]; c.Height256 = Next(height_range) - height_range / 8;
        bool wet = Next(100) < wet_in_100;
        for (int l = 0; l < 6; ++l) { c.Theme[l] = Next(5) == 0 ? (Next(2) ? 0 : -3) : wet ? 101 + Next(7) : 101 + Next(2); c.Blend[l] = (unsigned char)(1 + Next(127)); }
    }
}
static void SetThemes()                                   // index 0 is wet, so that a missing test for "no theme" shows; 1, 2 dry; 3 to 5 wet; 6 a type without water; 7 water without a type
{
    static const long type[8] = { 3, 0, 0, 1, 2, 8, 7, 0 }; static const float height[8] = { 5.0f, 0.0f, 0.0f, 2.0f, 4.0f, 8.0f, 0.0f, 10.0f };
    for (int i = 0; i < 8; ++i) { g_themes[i].WaterType = type[i]; g_themes[i].WaterHeight = height[i]; }
}
static unsigned long g_weather[0x1328 / 4];
static float* Setting(long offset) { return (float*)((char*)g_weather + 0x114 + offset); }
static bool WorldHasData(long x, long y)                  // a cell on the edge of maps belongs to the map at it, else to the one left of it, above it, or both
{
    const Map* map = Owner(x, y); if (!map) map = Owner(x - 1, y); if (!map) map = Owner(x, y - 1); if (!map) map = Owner(x - 1, y - 1);
    return map && Holds(map, x - map->WorldX, y - map->WorldY);
}
static long Down(double v) { long n = (long)v; return n > v ? n - 1 : n; }
static bool Covered(const float* span, const float* pos)  // the ground lies at or above the top of the box in all four corners
{
    for (int c = 0; c < 4; ++c) {
        long x = c & 2 ? -Down(-((double)pos[0] + span[0] * 0.5)) : Down((double)pos[0] - span[0] * 0.5), y = c & 1 ? -Down(-((double)pos[1] + span[1] * 0.5)) : Down((double)pos[1] - span[1] * 0.5);
        const Map* map = Owner(x, y); if (!WorldHasData(x, y) || (map ? GroundOf(map, x - map->WorldX, y - map->WorldY) : 0.0) < (double)pos[2] + span[2] * 0.5) return false;
    }
    return true;
}

int main()
{
    SetUp(0); g_maps[3].Width = g_maps[3].Height = 32; g_maps[4].GameMap = &g_games[4];
    for (int m = 1; m < 5; ++m) { g_games[m].Width = g_games[m].Height = 32; for (int y = 0; y < 33; ++y) for (int x = 0; x < 33; ++x) g_games[m].Cells[y][x].Height256 = m == 1 ? 2560 + 64 * x : m == 2 ? 7680 : m == 3 ? 5120 : 6400; }   // 10 + x / 4; 30; 20; 25
    struct Box { const char* Name; float X, Y, Z; int Want; };
    static const Box boxes[] = {
        { "in one map, under the ground", 74.5f, 106.5f, 5.0f, 1 }, { "in one map, above the ground", 74.5f, 106.5f, 20.0f, 0 }, { "in one map, one side too low", 74.5f, 106.5f, 11.2f, 0 }, { "in one map, just covered", 74.5f, 106.5f, 10.9f, 1 },
        { "the ground exactly at the top", 110.5f, 106.5f, 29.0f, 1 }, { "the ground a little under the top", 110.5f, 106.5f, 29.01f, 0 },
        { "across an edge, covered", 95.5f, 106.5f, 13.0f, 1 }, { "across an edge, above the left map", 95.5f, 106.5f, 18.0f, 0 }, { "across an edge, the other map alone is high", 95.5f, 106.5f, 28.0f, 0 },
        { "across the corner of four maps, covered", 95.5f, 127.5f, 16.0f, 1 }, { "across the corner, above one of the four", 95.5f, 127.5f, 18.5f, 0 }, { "across the corner, above two of the four", 95.5f, 127.5f, 22.0f, 0 },
        { "half off the maps", 64.5f, 106.5f, 0.0f, 0 }, { "behind the last map", 126.5f, 150.5f, 0.0f, 0 }, { "wholly off the maps", 20.0f, 20.0f, -50.0f, 0 }, { "far off", 400.0f, 100.0f, -50.0f, 0 }
    };
    Setting(0xc0)[0] = Setting(0xc0)[1] = 4.0f; Setting(0xc0)[2] = 2.0f;
    for (int b = 0; b < (int)(sizeof boxes / sizeof boxes[0]); ++b) if (ToGround(g_weather, 0, &boxes[b].X) != boxes[b].Want || (boxes[b].Want != 0) != Covered(Setting(0xc0), &boxes[b].X)) { std::printf("%s\n", boxes[b].Name); ++g_bad; }
    static const float deep[3] = { 95.5f, 127.5f, -5.0f };                                    // under height 0: only the missing data of one map can show this box
    if (ToGround(g_weather, 0, deep) != 1) Bad("deep box over four maps", 0, 0);
    for (int hole = 1; hole < 5; ++hole) { g_maps[hole].GameMap = 0; if (ToGround(g_weather, 0, deep) != 0) Bad("deep box, a map without data", hole, 0); g_maps[hole].GameMap = &g_games[hole]; }
    Fill(2000, 50); long covered = 0; static const float part[5] = { 0.0f, 0.5f, 0.1f, 0.75f, 0.9f };
    for (int v = 0; v < kVariants; ++v) { SetUp(v); for (int i = 0; i < 2000; ++i) {
        float* span = Setting(0xc0); float pos[3]; for (int k = 0; k < 3; ++k) span[k] = (float)(1 + Next(4));
        pos[0] = 60.0f + Next(104) + part[Next(5)]; pos[1] = 92.0f + Next(72) + part[Next(5)]; pos[2] = (float)(Next(9) - 8);
        if (i % 3 == 0) { pos[0] = 64.0f + 32.0f * Next(3) + (Next(3) - 1) * 0.5f; pos[1] = i % 2 ? 128.0f : 97.0f + Next(30); }          // round the shared edges
        bool want = Covered(span, pos); if (want) ++covered; if (ToGround(g_weather, 0, pos) != (want ? 1 : 0)) Bad("box", v, i);
    } }
    if (covered < 2000 || covered > 22000) Bad("the boxes do not reach both answers", covered, 0);
    if (g_bad) { std::printf("00b52dd0_TEST FAIL\n"); return 1; }
    std::printf("00b52dd0_TEST PASS\n"); return 0;
}
