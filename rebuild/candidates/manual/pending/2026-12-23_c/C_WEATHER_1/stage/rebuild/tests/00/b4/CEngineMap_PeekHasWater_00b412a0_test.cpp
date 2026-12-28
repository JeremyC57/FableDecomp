// Behaviour test for 0x00B412A0, CEngineMap::PeekHasWater. It links the row's object.
// Cases for the layers (all layers with a theme are looked at, any water type counts), for a water type without depth, depth without a type and depth on both sides of
// 0.001, then twelve arrangements of four maps with 361 cells each. The depth is the one of the same object (0x00B40BD0).
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Water@16=?PeekHasWater@CEngineMap@@QBE_NJJ@Z")
#pragma comment(linker, "/alternatename:?GetDefClassIndexFromGlobalIndex@CDefinitionManager@@QBEJJ@Z=@ClassIndex@12")
#pragma comment(linker, "/alternatename:?Normalise@C2DVector@@QAEAAV1@XZ=@Normalise2@4")

extern "C" bool __fastcall Water(const void* map, int, long x, long y);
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
static long g_wanted_lookups;
static double DepthOf(const Map* map, long x, long y)
{
    Place p = Find(map, x, y); if (!p.Holder) return 0.0; const Cell& c = p.Holder->Cells[p.Y][p.X]; if (c.Theme[0] <= 0) return 0.0;
    double depth = c.Blend[0] * (double)g_themes[c.Theme[0] - 100].WaterHeight; ++g_wanted_lookups;
    if (c.Theme[1] > 0) {
        depth += c.Blend[1] * (double)g_themes[c.Theme[1] - 100].WaterHeight; ++g_wanted_lookups;
        if (c.Theme[2] > 0) { depth += (unsigned char)(255 - c.Blend[0] - c.Blend[1]) * (double)g_themes[c.Theme[2] - 100].WaterHeight; ++g_wanted_lookups; }
    }
    return depth / 255.0;
}
static int LayersWithTheme(const Map* map, long x, long y) { Place p = Find(map, x, y); int n = 0; if (p.Holder) while (n < 3 && p.Holder->Cells[p.Y][p.X].Theme[n] > 0) ++n; return n; }
static bool TypeOf(const Map* map, long x, long y) { Place p = Find(map, x, y); for (int l = 0, n = LayersWithTheme(map, x, y); l < n; ++l) if (g_themes[p.Holder->Cells[p.Y][p.X].Theme[l] - 100].WaterType) return true; return false; }
static bool WaterOf(const Map* map, long x, long y) { return TypeOf(map, x, y) && DepthOf(map, x, y) > 0.001; }
static const long kCells[] = { -100, -33, -1, 0, 1, 3, 4, 5, 15, 16, 19, 20, 31, 32, 33, 36, 63, 64, 200 };
static const int kCount = sizeof kCells / sizeof kCells[0];
static void Clear() { g_lookups = g_wanted_lookups = 0; for (int m = 0; m < 5; ++m) g_games[m].Heights = g_games[m].Themes = g_games[m].Blends = 0; }

unsigned long GFastOneOverSqrtTable[128];                 // the engine's table: exponent bit and six bits of the number -> eight bits of 1 / sqrt
extern "C" float* __fastcall Normalise2(float* v) { Bad("a normal is asked for", 0, 0); return v; }

int main()
{
    struct Case { long T0, T1, T2; bool Want; long Themes, Lookups; };
    static const Case cases[] = {
        { 0, 103, 103, false, 1, 0 }, { -1, 103, 103, false, 1, 0 }, { 101, 0, 103, false, 2, 1 }, { 101, -1, 103, false, 2, 1 }, { 101, 101, 0, false, 3, 2 }, { 101, 102, 101, false, 3, 3 },
        { 103, 0, 0, true, 4, 2 }, { 106, 102, 101, false, 6, 6 }, { 101, 104, 0, true, 6, 4 }, { 101, 104, 101, true, 6, 6 }, { 101, 101, 105, true, 6, 6 }, { 107, 107, 107, false, 3, 3 }
    };
    SetUp(0); SetThemes();
    for (int i = 0; i < (int)(sizeof cases / sizeof cases[0]); ++i) {
        const Case& c = cases[i]; Cell& cell = g_games[1].Cells[4][3]; cell.Theme[0] = c.T0; cell.Theme[1] = c.T1; cell.Theme[2] = c.T2; cell.Theme[3] = 103; cell.Blend[0] = cell.Blend[1] = 85; Clear();
        if (Water(&g_maps[1], 0, 3, 4) != c.Want || g_games[1].Themes != c.Themes || g_lookups != c.Lookups) { std::printf("case %d: themes %ld lookups %ld\n", i, g_games[1].Themes, g_lookups); ++g_bad; }
    }
    Cell& shallow = g_games[1].Cells[4][3]; shallow.Theme[0] = 103; shallow.Theme[1] = 0; shallow.Blend[0] = 255;
    g_themes[3].WaterHeight = 0.0009f; if (Water(&g_maps[1], 0, 3, 4)) Bad("0.0009 deep", 0, 0);
    g_themes[3].WaterHeight = 0.0011f; if (!Water(&g_maps[1], 0, 3, 4)) Bad("0.0011 deep", 0, 0);
    Fill(5000, 35); SetThemes();
    for (int v = 0; v < kVariants; ++v) { SetUp(v); for (int m = 1; m < 5; ++m) for (int i = 0; i < kCount; ++i) for (int j = 0; j < kCount; ++j) {
        const Map* map = &g_maps[m]; long x = kCells[i], y = kCells[j]; Clear();
        if (Water(map, 0, x, y) != WaterOf(map, x, y)) Bad("water", x, y);
    } }
    if (g_bad) { std::printf("00b412a0_TEST FAIL\n"); return 1; }
    std::printf("00b412a0_TEST PASS\n"); return 0;
}
