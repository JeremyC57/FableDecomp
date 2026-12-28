"""mkt.py : b/ROW.cpp (tests that link the row's object) for the 18 rows; gen.py adds the linker lines"""
import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_WEATHER_1/'
def leaf(a): return re.search(r'^// Leaf: (\S+)',open(R+'e/%s.cpp'%a,encoding='latin-1').read(),re.M)[1]
BASE='''static int g_bad;
static void Bad(const char* what, long a, long b) { if (g_bad++ < 12) std::printf("%s (%ld, %ld)\\n", what, a, b); }
static bool Near(double a, double b, double limit) { double d = a > b ? a - b : b - a; double m = b < 0 ? -b : b; return d <= limit * (1.0 + m); }
'''
RND='''static unsigned long g_seed = 1;
static long Next(long n) { g_seed = g_seed * 1103515245UL + 12345UL; return (long)((g_seed >> 16) & 0x7fff) % n; }
'''
MAP=RND+'''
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
'''
WET='''static long g_wanted_lookups;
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
'''
WLD='//@K ?GPEngineWorldMap@NEngineInternal@@3PAVCEngineWorldMap@@A ?GPLandscapeRenderer@NEngineInternal@@3PAVCEngineLandscapeRenderer@@A ?GPDefinitionManager@NEngineInternal@@3PBVCDefinitionManager@@B\n'
S_DEF='//@S ?GetDefClassIndexFromGlobalIndex@CDefinitionManager@@QBEJJ@Z @ClassIndex@12\n'
S_N2='//@S ?Normalise@C2DVector@@QAEAAV1@XZ @Normalise2@4\n//@K ?GFastOneOverSqrtTable@@3PAKA\n'
TAB='''
unsigned long GFastOneOverSqrtTable[128];                 // the engine's table: exponent bit and six bits of the number -> eight bits of 1 / sqrt
'''
TABF='''static double Root(double v) { double r = v > 1.0 ? v : 1.0; for (int i = 0; i < 60; ++i) r = 0.5 * (r + v / r); return r; }
static void MakeTable()
{
    for (unsigned long i = 0; i < 128; ++i) { double n = 1.0 + ((i & 63) + 0.5) / 64.0; if (!(i & 64)) n *= 2.0; float r = (float)(1.0 / Root(n)); unsigned long bits; std::memcpy(&bits, &r, 4); GFastOneOverSqrtTable[i] = (bits >> 15) & 0xff; }
}
extern "C" float* __fastcall Normalise2(float* v) { double r = 1.0 / Root((double)v[0] * v[0] + (double)v[1] * v[1]); v[0] = (float)(v[0] * r); v[1] = (float)(v[1] * r); return v; }
static void NormalOf(const Map* map, long x, long y, double* n)
{
    double dx = GroundOf(map, x - 1, y) - GroundOf(map, x + 1, y), dy = GroundOf(map, x, y - 1) - GroundOf(map, x, y + 1), a = 1.0 / Root(dx * dx + 4.0), b = 1.0 / Root(dy * dy + 4.0);
    n[0] = dx * a; n[1] = dy * b; n[2] = 4.0 * a * b; double r = 1.0 / Root(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]); for (int i = 0; i < 3; ++i) n[i] *= r;
}
'''
NONORM='extern "C" float* __fastcall Normalise2(float* v) { Bad("a normal is asked for", 0, 0); return v; }\n'
T=[]
def test(a,about,target,decl,body,kind,stubs='',extra=''):
    """kind: file = the map file (all its outside symbols), normal = the same with real normals, type = 00b40670, land = weather with maps, bare = no maps"""
    m=kind!='bare'; t="// Behaviour test for 0x%s, %s. It links the row's object.\n"%(a.upper(),about[0])+''.join('// %s\n'%l for l in about[1:])
    t+='//@T %s %s\n'%(leaf(a),target)+stubs+(S_DEF if kind in('file','normal','type') else '')+(S_N2 if kind in('file','normal') else '')+(WLD if m else '')
    t+=decl+'\n'+BASE+(MAP if m else '')+(WET if kind in('file','normal','type') else '')+(TAB if kind in('file','normal') else '')+{'file':NONORM,'normal':TABF}.get(kind,'')+extra+'\nint main()\n{\n'+body
    t+='    if (g_bad) { std::printf("%s_TEST FAIL\\n"); return 1; }\n    std::printf("%s_TEST PASS\\n"); return 0;\n}\n'%(a,a)
    k=re.findall(r'(?m)^//@K (.*)$',t)
    if k: t=re.sub(r'(?m)^//@K .*\n','',t); t=t.replace('//@T ','//@K %s\n//@T '%' '.join(k),1)
    open(R+'b/%s.cpp'%a,'w').write(t); T.append(a)
LOOP='''    Fill(%s, %s); SetThemes();
    for (int v = 0; v < kVariants; ++v) { SetUp(v); for (int m = 1; m < 5; ++m) for (int i = 0; i < kCount; ++i) for (int j = 0; j < kCount; ++j) {
        const Map* map = &g_maps[m]; long x = kCells[i], y = kCells[j]; Clear();
%s    } }
'''
TWELVE='Twelve arrangements of four maps, 361 cells inside, beside and far off each map'
test('00b439c0',['CEngineMap::PeekLandscapeHeight',TWELVE+': the height comes from the map, from the map that holds the cell in the world,','or from the nearest cell of its own edge; it is snapped to 1/128 with a half going to the even neighbour, and exactly one height is asked for.'],'@Ground@16',
'extern "C" float __fastcall Ground(const void* map, int, long x, long y);',
LOOP%(5000,50,'''        double got = Ground(map, 0, x, y), want = GroundOf(map, x, y); const Game* holder = Find(map, x, y).Holder;
        if (got != want) Bad("height", x, y);
        for (int k = 1; k < 5; ++k) if (g_games[k].Heights != (holder == &g_games[k] ? 1 : 0)) Bad("heights asked", x, y);
''')+'''    SetUp(0); g_games[1].Cells[2][2].Height256 = 1; if (Ground(&g_maps[1], 0, 2, 2) != 0.0f) Bad("half of 1/128", 0, 0);
    g_games[1].Cells[2][2].Height256 = 3; if (Ground(&g_maps[1], 0, 2, 2) != 0.015625f) Bad("one and a half", 0, 0);
    g_games[1].Cells[2][2].Height256 = -3; if (Ground(&g_maps[1], 0, 2, 2) != -0.015625f) Bad("minus one and a half", 0, 0);
''','file')
for a,n,sig,ret,fn,cnt in (('00b43720','PeekThemeId','Id','long','Theme','Themes'),('00b43870','PeekThemeBlend','Blend','unsigned char','Blend','Blends')):
    test(a,['CEngineMap::%s'%n,TWELVE+', six layers: the value comes from the map, from the map that holds the cell','in the world, or from the nearest cell of its own edge; the draw interface is asked once, for the same layer; a map without data gives 0.'],'@%s@20'%sig,
'extern "C" %s __fastcall %s(const void* map, int, long x, long y, long layer);'%(ret,sig),
LOOP%(5000,50,'''        long layer = (i + j) %% 6, got = %s(map, 0, x, y, layer); Place p = Find(map, x, y);
        if (got != (p.Holder ? p.Holder->Cells[p.Y][p.X].%s[layer] : 0)) Bad("value", x, y);
        for (int k = 1; k < 5; ++k) if (g_games[k].%s != (p.Holder == &g_games[k] ? 1 : 0) || g_games[k].Heights || (p.Holder == &g_games[k] && g_games[k].Layer != layer)) Bad("asked", x, y);
'''%(sig,fn,cnt)),'file')
CASES='''    struct Case { long T0, T1, T2; bool Want; long Themes, Lookups; };
    static const Case cases[] = {
%s    };
    SetUp(0); SetThemes();
    for (int i = 0; i < (int)(sizeof cases / sizeof cases[0]); ++i) {
        const Case& c = cases[i]; Cell& cell = g_games[1].Cells[4][3]; cell.Theme[0] = c.T0; cell.Theme[1] = c.T1; cell.Theme[2] = c.T2; cell.Theme[3] = 103; cell.Blend[0] = cell.Blend[1] = 85; Clear();
        if (%s(&g_maps[1], 0, 3, 4) != c.Want || g_games[1].Themes != c.Themes || g_lookups != c.Lookups) { std::printf("case %%d: themes %%ld lookups %%ld\\n", i, g_games[1].Themes, g_lookups); ++g_bad; }
    }
'''
test('00b40260',['CEngineMap::PeekHasWaterFast','Ten cases for the layers (a layer without a theme ends the search, a water type ends it with true, a dry one goes on, no fourth layer), then twelve arrangements of','four maps with 361 cells each; the number of layers asked is checked too.'],'@Fast@16','extern "C" bool __fastcall Fast(const void* map, int, long x, long y);',
CASES%('''        { 0, 103, 103, false, 1, 0 }, { -2, 103, 103, false, 1, 0 }, { 103, 101, 101, true, 1, 1 }, { 101, 105, 102, true, 2, 2 }, { 101, 0, 103, false, 2, 1 },
        { 101, 102, 104, true, 3, 3 }, { 101, 102, 0, false, 3, 2 }, { 101, 102, 101, false, 3, 3 }, { 106, 0, 0, true, 1, 1 }, { 107, 0, 0, false, 2, 1 }
''','Fast')+LOOP%(5000,35,'''        if (Fast(map, 0, x, y) != TypeOf(map, x, y)) Bad("water", x, y);
'''),'file')
test('00b412a0',['CEngineMap::PeekHasWater','Cases for the layers (all layers with a theme are looked at, any water type counts), for a water type without depth, depth without a type and depth on both sides of','0.001, then twelve arrangements of four maps with 361 cells each. The depth is the one of the same object (0x00B40BD0).'],'@Water@16','extern "C" bool __fastcall Water(const void* map, int, long x, long y);',
CASES%('''        { 0, 103, 103, false, 1, 0 }, { -1, 103, 103, false, 1, 0 }, { 101, 0, 103, false, 2, 1 }, { 101, -1, 103, false, 2, 1 }, { 101, 101, 0, false, 3, 2 }, { 101, 102, 101, false, 3, 3 },
        { 103, 0, 0, true, 4, 2 }, { 106, 102, 101, false, 6, 6 }, { 101, 104, 0, true, 6, 4 }, { 101, 104, 101, true, 6, 6 }, { 101, 101, 105, true, 6, 6 }, { 107, 107, 107, false, 3, 3 }
''','Water')+'''    Cell& shallow = g_games[1].Cells[4][3]; shallow.Theme[0] = 103; shallow.Theme[1] = 0; shallow.Blend[0] = 255;
    g_themes[3].WaterHeight = 0.0009f; if (Water(&g_maps[1], 0, 3, 4)) Bad("0.0009 deep", 0, 0);
    g_themes[3].WaterHeight = 0.0011f; if (!Water(&g_maps[1], 0, 3, 4)) Bad("0.0011 deep", 0, 0);
'''+LOOP%(5000,35,'''        if (Water(map, 0, x, y) != WaterOf(map, x, y)) Bad("water", x, y);
'''),'file')
test('00b40bd0',['CEngineMap::PeekWaterDepth','A worked case (blends 100, 50 and the rest 105; the blend of the third layer is never asked), then twelve arrangements of four maps with 361 cells each: the sum of','the water heights of the layers by their blends, up to the first layer without a theme.'],'@Depth@16','extern "C" float __fastcall Depth(const void* map, int, long x, long y);',
'''    SetUp(0); SetThemes(); Cell& cell = g_games[1].Cells[1][1]; cell.Theme[0] = 103; cell.Theme[1] = 104; cell.Theme[2] = 105; cell.Blend[0] = 100; cell.Blend[1] = 50; cell.Blend[2] = 7; Clear();
    if (!Near(Depth(&g_maps[1], 0, 1, 1), (100 * 2.0 + 50 * 4.0 + 105 * 8.0) / 255.0, 1e-6) || g_games[1].Blends != 2 || g_lookups != 3) Bad("worked case", g_games[1].Blends, g_lookups);
'''+LOOP%(5000,60,'''        double want = DepthOf(map, x, y), got = Depth(map, 0, x, y);
        if (!Near(got, want, 1e-6) || (want == 0.0 && got != 0.0)) Bad("depth", x, y);
        if (g_lookups != g_wanted_lookups) Bad("lookups", g_lookups, g_wanted_lookups);
'''),'file')
test('00b41a80',['CEngineMap::PeekWaterHeight',TWELVE+': the snapped ground plus the depth of the water, 0 where the water is not','deeper than 0.001; the ground is asked for only where there is water. Then depths on both sides of 0.001.'],'@Surface@16','extern "C" float __fastcall Surface(const void* map, int, long x, long y);',
LOOP%(5000,60,'''        double depth = DepthOf(map, x, y), want = depth > 0.001 ? GroundOf(map, x, y) + depth : 0.0; long asked = 0;
        if (!Near(Surface(map, 0, x, y), want, 1e-6)) Bad("height", x, y);
        for (int k = 1; k < 5; ++k) asked += g_games[k].Heights;
        if (asked > (depth > 0.001 ? 1 : 0)) Bad("ground asked", x, y);
''')+'''    SetUp(0); Cell& cell = g_games[1].Cells[4][2]; cell.Theme[0] = 103; cell.Theme[1] = 0; cell.Blend[0] = 255; cell.Height256 = 512;
    g_themes[3].WaterHeight = 0.0009f; if (Surface(&g_maps[1], 0, 2, 4) != 0.0f) Bad("0.0009 deep", 0, 0);
    g_themes[3].WaterHeight = 0.0011f; if (!Near(Surface(&g_maps[1], 0, 2, 4), 2.0011, 1e-6)) Bad("0.0011 deep", 0, 0);
''','file')
for a,n,tgt,first,what in (('00b41770','PeekInterpolatedWaterHeight','MeanSurface','WaterOf','GroundOf(map, i, j) + depth'),('00b41c30','PeekInterpolatedWaterDepth','MeanDepth','TypeOf','depth')):
    test(a,['CEngineMap::%s'%n,'Sparse water, distances -1 to 3, cells on and off four maps: the mean over the square round the cell when it has water%s, else round'%(' (with depth)' if a=='00b41770' else ' (by type alone)'),'the first cell with a water type, column by column; 0 without any. Cells not deeper than 0.001 do not count.'],'@%s@20'%tgt,'extern "C" float __fastcall %s(const void* map, int, long x, long y, long distance);'%tgt,
'''    SetThemes(); g_themes[5].WaterHeight = 0.0009f; long moved = 0, dry = 0, own = 0, shallow = 0;      // theme 5: a water type, but never deeper than 0.0009
    for (int round = 0; round < 6; ++round) { Fill(3000, round < 3 ? 4 : 30); SetUp(round == 5 ? 1 : 0); for (int m = 1; m < 5; ++m) for (long x = -3; x < 36; x += 3) for (long y = -3; y < 36; y += 2) for (long distance = -1; distance < 4; ++distance) {
        const Map* map = &g_maps[m]; long cx = x, cy = y; bool found = %s(map, x, y);
        if (found) ++own;
        else for (long i = x - distance; i <= x + distance && !found; ++i) for (long j = y - distance; j <= y + distance && !found; ++j) if (TypeOf(map, i, j)) { cx = i; cy = j; found = true; ++moved; }
        double sum = 0.0; long cells = 0;
        if (found) { for (long i = cx - distance; i <= cx + distance; ++i) for (long j = cy - distance; j <= cy + distance; ++j) { double depth = DepthOf(map, i, j); if (depth > 0.001) { sum += %s; ++cells; } else if (depth > 0.0) ++shallow; } }
        else ++dry;
        if (!Near(%s(map, 0, x, y, distance), cells ? sum / cells : 0.0, 1e-5)) Bad("mean", x, y);
    } }
    if (moved < 500 || dry < 500 || own < 500 || shallow < 500) Bad("the cases do not reach every branch", moved, dry);
'''%(first,what,tgt),'file')
test('00b3f5e0',['CEngineMap::PeekMapNormal',TWELVE+': the normal of the slopes between the four neighbours, against exact','arithmetic (the table root of the engine is right to about 0.0001). The table and C2DVector::Normalise are the test\'s own.'],'@Normal@20','extern "C" float* __fastcall Normal(const void* map, int, float* out, long x, long y);',
'''    MakeTable();
'''+LOOP%(1200,50,'''        float got[3] = { 9.0f, 9.0f, 9.0f }; double want[3]; if (Normal(map, 0, got, x, y) != got) Bad("result", x, y); NormalOf(map, x, y, want);
        for (int k = 0; k < 3; ++k) if (!Near(got[k], want[k], 0.0005)) Bad("normal", x, y);
''')+'''    SetUp(0); for (int r = 0; r < 32; ++r) for (int c = 0; c < 32; ++c) g_games[1].Cells[r][c].Height256 = 700; float flat[3]; Normal(&g_maps[1], 0, flat, 5, 5);
    if (flat[0] != 0.0f || flat[1] != 0.0f || !Near(flat[2], 1.0, 0.0002)) Bad("flat ground", 0, 0);
''','normal')
test('00b3fc40',['CEngineMap::PeekInterpolatedMapNormal','Points on whole cells, halves, quarters and tenths, on both sides of 0: the normals of the four corners by their share of the cell, made one long, against exact','arithmetic (tolerance as for 0x00B3F5E0, whose code the object holds). Whole numbers below 0 stay, fractions go down.'],'@Blended@20','extern "C" float* __fastcall Blended(const void* map, int, float* out, float x, float y);',
'''    static const float at[] = { 3.25f, 5.6f, 3.0f, -0.25f, 2.75f, 7.9f, -3.1f, 10.5f, 0.125f, -2.0f, -1.5f, 2.5f, 3.5f, 0.0f, -0.5f, 31.5f, 30.75f, 33.0f, 12.0f, 19.9f }; const int n = sizeof at / sizeof at[0];
    MakeTable(); Fill(1200, 50); SetThemes();
    for (int v = 0; v < kVariants; ++v) { SetUp(v); for (int m = 1; m < 5; ++m) for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) {
        const Map* map = &g_maps[m]; float got[3]; double c[4][3], want[3]; long ix = (long)at[i], iy = (long)at[j]; if (ix > at[i]) --ix; if (iy > at[j]) --iy; double fx = (double)at[i] - ix, fy = (double)at[j] - iy;
        if (Blended(map, 0, got, at[i], at[j]) != got) Bad("result", i, j);
        NormalOf(map, ix, iy, c[0]); NormalOf(map, ix + 1, iy, c[1]); NormalOf(map, ix, iy + 1, c[2]); NormalOf(map, ix + 1, iy + 1, c[3]); double sum = 0.0;
        for (int k = 0; k < 3; ++k) { want[k] = c[0][k] * (1 - fx) * (1 - fy) + c[1][k] * fx * (1 - fy) + c[2][k] * (1 - fx) * fy + c[3][k] * fx * fy; sum += want[k] * want[k]; }
        for (int l = 0; l < 3; ++l) if (!Near(got[l], want[l] / Root(sum), 0.0005)) Bad("normal", i, j);
    } }
''','normal')
test('00b40670',['CEngineMap::PeekWaterType','All thousand sets of three water types with each layer absent, without a class, or present, theme 0 without and with a type; then twelve arrangements of four maps with 361 cells each. The first real','type wins; "none" and the shore dummy (7) let the next layer speak; a third layer counts only behind a second one with a type. Three themes and three classes are asked.'],'@Type@16','extern "C" long __fastcall Type(const void* map, int, long x, long y);',
'''    SetUp(0); SetThemes();
    for (int i = 0; i < 27; ++i) {
        int mode[3] = { i % 3, i / 3 % 3, i / 9 }; Cell& cell = g_games[1].Cells[4][3];
        for (int l = 0; l < 3; ++l) cell.Theme[l] = mode[l] == 0 ? 0 : mode[l] == 1 ? 100 : 101 + l;        // 100: a theme whose class index is 0
        for (int t = 0; t < 2000; ++t) {                                                                   // theme 0 without a type, then with one: only the first layer may read it
            long none = t < 1000 ? 0 : 3, type[3] = { t % 10, t / 10 % 10, t / 100 % 10 }; for (int l = 0; l < 3; ++l) { g_themes[1 + l].WaterType = type[l]; if (mode[l] != 2) type[l] = l ? 0 : none; }
            g_themes[0].WaterType = none; Clear(); long got = Type(&g_maps[1], 0, 3, 4);
            if (got != Wanted(type[0], type[1], type[2]) || g_games[1].Themes != 3 || g_lookups != 3) Bad("types", i, t);
        }
    }
'''+LOOP%(5000,60,'''        g_themes[0].WaterType = 0; Place p = Find(map, x, y); long type[3] = { 0, 0, 0 };
        if (p.Holder) for (int l = 0; l < 3; ++l) { long theme = p.Holder->Cells[p.Y][p.X].Theme[l]; if (theme > 0) type[l] = g_themes[theme - 100].WaterType; }
        if (Type(map, 0, x, y) != Wanted(type[0], type[1], type[2])) Bad("type", x, y);
        for (int k = 1; k < 5; ++k) if (g_games[k].Themes != (p.Holder == &g_games[k] ? 3 : 0)) Bad("themes asked", x, y);
'''),'type',extra='''static bool Real(long type) { return type != 0 && type != 7; }
static long Wanted(long first, long second, long third)
{
    if (Real(first) || second == 0) return first;
    if (Real(second)) return second;
    return third ? third : 7;
}
''')
# ---- weather
WM='static unsigned long g_weather[0x1328 / 4];\n'
WR=WM+'static float* Setting(long offset) { return (float*)((char*)g_weather + 0x114 + offset); }\n'
test('00b51f60',['CEngineWeatherRenderer::ClipBoxToCamera','The distance less the smallest of the three spans against the radius (equality is still near), then the camera\'s test with the box matrix (spans on the diagonal, the','position in the last row); a value that is no number clips the box. The settings stay as they are.'],'@ToCamera@16','''class CEngineCamera; namespace NEngineInternal { CEngineCamera* GPCamera; }
extern "C" int __fastcall ToCamera(const void* renderer, int, const float* pos, float radius);''',
'''    Run(2, 4, 6, 8, 6, true, 0, 1); Run(4, 2, 6, 8, 5.9f, true, 1, 0); Run(4, 6, 2, 8, 6, false, 1, 1); Run(2, 4, 6, 0, 0, true, 0, 1); Run(-2, 4, 6, 0, 1, true, 1, 0); Run(4, 4, 4, 7, 3, true, 0, 1);
    unsigned long bits = 0x7fc00000; float none; std::memcpy(&none, &bits, 4); Run(2, 4, 6, 8, none, true, 1, 0); Run(2, 4, none, 8, 100, true, 1, 0); Run(2, 4, 6, none, 100, true, 1, 0);
    float pos[3] = { 1.0f, 2.0f, 3.0f }, at[3] = { 3.0f, 5.0f, 9.0f }; std::memcpy(g_camera + 0x54 / 4, at, sizeof at); std::memcpy(g_pos, pos, sizeof pos); Setting(0xc0)[0] = Setting(0xc0)[1] = Setting(0xc0)[2] = 1.0f; g_answer = true;
    if (ToCamera(g_weather, 0, pos, 6.0f) != 0 || ToCamera(g_weather, 0, pos, 5.99f) != 1) Bad("seven away in three directions", 0, 0);
''','bare','''//@S ?ClipBox@CEngineCamera@@QBE_NABVCMatrix3x4@@@Z @ClipBox@12
//@K ?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A
''',WR+'''static unsigned long g_camera[0x228 / 4]; static float g_pos[3]; static bool g_answer; static int g_calls;
extern "C" bool __fastcall ClipBox(const void* camera, int, const float* box)
{
    const float* span = Setting(0xc0); ++g_calls; if (camera != g_camera) Bad("camera", 0, 0);
    for (int i = 0; i < 12; ++i) if (box[i] != (i > 8 ? g_pos[i - 9] : i % 4 == 0 ? span[i / 4] : 0.0f)) Bad("box matrix", i, 0);
    return g_answer;
}
static void Run(float sx, float sy, float sz, float distance, float radius, bool answer, int want, int calls)
{
    NEngineInternal::GPCamera = (CEngineCamera*)g_camera; float span[3] = { sx, sy, sz }, pos[3] = { 10.0f, 20.0f, 30.0f }, at[3] = { 10.0f + distance, 20.0f, 30.0f };
    std::memcpy(Setting(0xc0), span, sizeof span); std::memcpy(g_camera + 0x54 / 4, at, sizeof at); std::memcpy(g_pos, pos, sizeof pos); g_answer = answer; g_calls = 0;
    int got = ToCamera(g_weather, 0, pos, radius); if (got != want || g_calls != calls) Bad("answer, calls", got, g_calls);
    if (std::memcmp(Setting(0xc0), span, sizeof span)) Bad("settings changed", 0, 0);
}
''')
test('00b52090',['CEngineWeatherRenderer::ClipBoxToWeatherMaskSphere','Three mask spheres and the sphere of the box: inside each one, outside all, and exactly on the edge, which is outside.'],'@ToMasks@12','extern "C" int __fastcall ToMasks(const void* renderer, int, const float* pos);',
'''    static const float mask[3][4] = { { 0, 0, 0, 1 }, { 100, 0, 0, 5 }, { 0, 50, 0, 2 } }; for (int m = 0; m < 3; ++m) std::memcpy((char*)g_weather + 0x66c + 0x5c * m, mask[m], 16);
    static const float at[][4] = { { 2.5f, 0, 0, 1 }, { 106, 0, 0, 1 }, { 0, 54.5f, 0, 0 }, { 0, 0, 3, 0 }, { 0, 0, 2.99f, 1 }, { 0, 46.01f, 0, 1 }, { 0, 46, 0, 0 }, { 93, 0, 0, 0 }, { 93.01f, 0, 0, 1 }, { 100, 4, 5, 1 }, { 100, 5, 5, 0 }, { -2, -2, -2, 0 }, { 50, 50, 50, 0 } };
    for (int i = 0; i < (int)(sizeof at / sizeof at[0]); ++i) if (ToMasks(g_weather, 0, at[i]) != (int)at[i][3]) Bad("position", i, 0);
    if (g_asked != 13) Bad("radius asked", g_asked, 13);
''','bare','//@S ?GetBoxBoundingSphereRadiusSquared@CEngineWeatherRenderer@@ABEMXZ @RadiusSquared@4\n',WM+'static int g_asked;\nextern "C" float __fastcall RadiusSquared(const void* renderer) { if (renderer != g_weather) Bad("renderer", 0, 0); ++g_asked; return 4.0f; }\n')
CONST='''struct Constant { const void* Manager; long Index; float V[4]; };
static Constant g_constants[80]; static int g_count; static void OnConstant();
extern "C" void __fastcall SetFloats(void* manager, int, unsigned long index, float x, float y, float z, float w) { Constant c = { manager, (long)index, { x, y, z, w } }; if (g_count < 80) g_constants[g_count++] = c; OnConstant(); }
extern "C" void __fastcall SetVector(void* manager, int edx, unsigned long index, const float* v, float w) { SetFloats(manager, edx, index, v[0], v[1], v[2], w); }
static void Want(int at, long index, double x, double y, double z, double w)
{
    const Constant& c = g_constants[at]; if (at >= g_count || c.Index != index || !Near(c.V[0], x, 1e-5) || !Near(c.V[1], y, 1e-5) || !Near(c.V[2], z, 1e-5) || !Near(c.V[3], w, 1e-5)) Bad("constant", at, index);
}
static float* Mask(int m) { return (float*)((char*)g_weather + 0x66c + 0x5c * m); }      // sphere, two box corners, 4 x 3 inverse transform
static void FillMasks() { for (int m = 0; m < 3; ++m) for (int i = 4; i < 22; ++i) Mask(m)[i] = (float)(1000 * m + 10 * i + 1); }
static void WantCommon(int at, long index)
{
    const float* span = Setting(0xc0); Want(at++, index++, span[0], span[1], span[2], 8388608.0);
    for (int m = 0; m < 3; ++m) { const float* v = Mask(m); for (int c = 0; c < 3; ++c) Want(at++, index++, v[10 + c], v[13 + c], v[16 + c], v[19 + c]); Want(at++, index++, v[4], v[5], v[6], 0.0); Want(at++, index++, v[7], v[8], v[9], 0.0); }
}
'''
SHS='''//@S ?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKMMMM@Z @SetFloats@28
//@S ?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKABVC3DVector@@M@Z @SetVector@20
//@K ?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A
'''
test('00b52160',['CEngineWeatherRenderer::SetCommonParticleShaderConstants','Sixteen constants from the given index on: the span, then for each mask three columns of its transform and the two corners of its box. A second run changes the manager,','the index and a mask during the first call: all are read again for each constant.'],'@Common@12','class CShaderRenderManager; namespace NEngineInternal { CShaderRenderManager* GPShaderRenderManager; }\nextern "C" void __fastcall Common(void* renderer, int, long* index);',
'''    float* span = Setting(0xc0); span[0] = 11.0f; span[1] = -22.0f; span[2] = 33.0f; FillMasks(); NEngineInternal::GPShaderRenderManager = (CShaderRenderManager*)g_managers;
    Common(g_weather, 0, &g_index); if (g_count != 16 || g_index != 23) Bad("count, index", g_count, g_index); WantCommon(0, 7);
    for (int i = 0; i < g_count; ++i) if (g_constants[i].Manager != g_managers) Bad("manager", i, 0);
    g_live = true; g_count = 0; g_index = 7; Common(g_weather, 0, &g_index); if (g_count != 16 || g_index != 33) Bad("second run: count, index", g_count, g_index);
    for (int k = 0; k < g_count; ++k) if (g_constants[k].Index != (k ? 17 + k : 7) || g_constants[k].Manager != (k ? g_managers + 1 : g_managers)) Bad("second run", k, g_constants[k].Index);
    if (g_constants[2].V[2] != -7.0f) Bad("second run: changed mask", 0, 0);
''','bare',SHS,WR+CONST+'''static unsigned long g_managers[2]; static long g_index = 7; static bool g_live;
static void OnConstant()
{
    if (g_index != g_constants[g_count - 1].Index + 1) Bad("index counted after the call", g_index, 0);
    if (g_live && g_count == 1) { g_index += 10; NEngineInternal::GPShaderRenderManager = (CShaderRenderManager*)(g_managers + 1); Mask(0)[17] = -7.0f; }
}
''')
LAND='''static bool WorldHasData(long x, long y)                  // a cell on the edge of maps belongs to the map at it, else to the one left of it, above it, or both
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
'''
test('00b52dd0',['CEngineWeatherRenderer::ClipBoxToLandscape','Boxes inside one map, across the edge of two maps, across the corner of four maps, half off and wholly off the maps, above and below the ground; one low corner or','one corner without data is enough to show a box. Then 24000 boxes in twelve arrangements of the maps against exact arithmetic, whole and broken positions.'],'@ToGround@12','extern "C" int __fastcall ToGround(const void* renderer, int, const float* pos);',
'''    SetUp(0); g_maps[3].Width = g_maps[3].Height = 32; g_maps[4].GameMap = &g_games[4];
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
    for (int b = 0; b < (int)(sizeof boxes / sizeof boxes[0]); ++b) if (ToGround(g_weather, 0, &boxes[b].X) != boxes[b].Want || (boxes[b].Want != 0) != Covered(Setting(0xc0), &boxes[b].X)) { std::printf("%s\\n", boxes[b].Name); ++g_bad; }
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
''','land','',WR+LAND)
REN='''class CEngineResourceManager; class CRenderManager; class CEnvironmentDef; class CEngineCamera; class CEngineEnvironment; class CDisplayManager; class CShaderRenderManager;
namespace NEngineInternal { CEngineResourceManager* GPResourceManager; CRenderManager* GPRenderManager; const CEnvironmentDef* GPEnvironmentDef; CEngineCamera* GPCamera; CEngineEnvironment* GPEngineEnvironment; CDisplayManager* GPDisplayManager; CShaderRenderManager* GPShaderRenderManager; }
'''
RSTUB=SHS+'''//@S ?ClipBox@CEngineCamera@@QBE_NABVCMatrix3x4@@@Z @ClipBox@12
//@S ?GetBoxBoundingSphereRadiusSquared@CEngineWeatherRenderer@@ABEMXZ @RadiusSquared@4
//@S ?ApplyVertexShader@CShaderRenderManager@@QAEXABVCVertexShader@@_N@Z @ApplyVertex@16
//@S ?ApplyPixelShader@CShaderRenderManager@@QAEXABVCPixelShader@@@Z @ApplyPixel@12
//@S ?RenderRainBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z @RainBox@12
//@S ?RenderSnowBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z @SnowBox@12
//@S ?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ @Restore@4
//@S ?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A _g_state_manager
//@K ?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A ?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A ?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A ?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A ?GPEngineEnvironment@NEngineInternal@@3PAVCEngineEnvironment@@A _malloc
'''
RF='''static unsigned long g_render[0x3f00 / 4], g_camera[0x228 / 4], g_resources[0x31e0 / 4], g_bank[0x30c / 4], g_def[0x200 / 4], g_shaders[4]; static void* g_infos[8 * 0x2c / 4]; static int g_restored;
extern "C" { void* g_state_manager = g_render; }
static void OnConstant() { if (g_constants[g_count - 1].Manager != g_shaders) Bad("shader manager", g_count, 0); }
extern "C" void __fastcall Restore(void* manager) { if (manager != g_render) Bad("state manager", 0, 0); ++g_restored; }
struct Step { int Kind; const void* What; float At[3]; };                                                    // 1 pixel shader, 2 vertex shader, 3 rain box, 4 snow box
static Step g_steps[1700], g_want[1700]; static int g_step_count, g_want_count;
static void Note(Step* list, int& count, int kind, const void* what, const float* at) { Step& s = list[count]; if (count < 1699) ++count; s.Kind = kind; s.What = what; for (int i = 0; i < 3; ++i) s.At[i] = at ? at[i] : 0.0f; }
extern "C" void __fastcall ApplyVertex(void* manager, int, const void* shader, bool flag) { if (manager != g_shaders || flag) Bad("vertex shader", flag, 0); Note(g_steps, g_step_count, 2, shader, 0); }
extern "C" void __fastcall ApplyPixel(void* manager, int, const void* shader) { if (manager != g_shaders) Bad("pixel shader", 0, 0); Note(g_steps, g_step_count, 1, shader, 0); }
extern "C" void __fastcall RainBox(void* renderer, int, const float* at) { Note(g_steps, g_step_count, 3, renderer, at); }
extern "C" void __fastcall SnowBox(void* renderer, int, const float* at) { Note(g_steps, g_step_count, 4, renderer, at); }
extern "C" float __fastcall RadiusSquared(const void*) { return 4.0f; }
static int g_views; static bool InView(const float* at) { return ((long)at[0] + 3 * (long)at[1] + (long)at[2] + 1000) % 5 != 0; }
extern "C" bool __fastcall ClipBox(const void* camera, int, const float* box) { ++g_views; if (camera != g_camera) Bad("camera", 0, 0); return InView(box + 9); }
struct Device { void** Table; }; static void* g_table[120]; static Device g_device = { g_table };
struct Bound { int Calls; unsigned long A, B, C, D; }; static Bound g_texture, g_stream, g_indices;
static long __stdcall SetTexture(void* device, unsigned long stage, void* texture) { Bound b = { g_texture.Calls + 1, stage, (unsigned long)texture, 0, 0 }; g_texture = b; if (device != &g_device) Bad("device", 0, 0); return 0; }
static long __stdcall SetStream(void*, unsigned long stream, void* buffer, unsigned long offset, unsigned long stride) { Bound b = { g_stream.Calls + 1, stream, (unsigned long)buffer, offset, stride }; g_stream = b; return 0; }
static long __stdcall SetIndices(void*, void* buffer) { Bound b = { g_indices.Calls + 1, (unsigned long)buffer, 0, 0, 0 }; g_indices = b; return 0; }
static double Sq(double v) { return v * v; }
// the walk over 81 boxes on nine levels, as the function has to do it: camera (or the saved answer), ground, masks
static void WantBoxes(double radius, int kind, long pixel, long vertex, long* saved)
{
    static float plain[729][3], masked[729][3]; int plains = 0, maskeds = 0; const float* span = Setting(0xc0); const float* eye = (const float*)(g_camera + 0x54 / 4); bool locked = ((char*)g_weather)[0x114 + 6] != 0;
    float smallest = span[0] < span[1] ? span[0] : span[1]; if (span[2] < smallest) smallest = span[2];
    for (int level = 1; level < 10; ++level) for (int i = 0; i < 81; ++i) {
        const float* box = Setting(0xe8) + 3 * i; float at[3] = { box[0], box[1], box[2] + (level - 5) * span[2] }; long& hidden = saved[i * level];
        if (!locked) hidden = Sq(eye[0] - at[0]) + Sq(eye[1] - at[1]) + Sq(eye[2] - at[2]) <= Sq(radius + smallest) && InView(at) ? 0 : 1;
        if (hidden || Covered(span, at)) continue;
        bool in_mask = false; for (int m = 0; m < 3; ++m) { const float* s = Mask(m); if (Sq(at[0] - s[0]) + Sq(at[1] - s[1]) + Sq(at[2] - s[2]) < Sq(s[3] + 2.0)) in_mask = true; }
        std::memcpy(in_mask ? masked[maskeds++] : plain[plains++], at, 12);
    }
    g_want_count = 0; Note(g_want, g_want_count, 1, (char*)g_weather + pixel, 0); Note(g_want, g_want_count, 2, (char*)g_weather + vertex, 0); for (int p = 0; p < plains; ++p) Note(g_want, g_want_count, kind, g_weather, plain[p]);
    Note(g_want, g_want_count, 2, (char*)g_weather + vertex + 8, 0); for (int q = 0; q < maskeds; ++q) Note(g_want, g_want_count, kind, g_weather, masked[q]);
    if (plains < 40 || maskeds < 10) Bad("the boxes do not reach every branch", plains, maskeds);
}
static void Compare(const long* saved)
{
    if (g_step_count != g_want_count) Bad("steps", g_step_count, g_want_count);
    for (int i = 0; i < g_step_count && i < g_want_count; ++i) if (g_steps[i].Kind != g_want[i].Kind || g_steps[i].What != g_want[i].What || std::memcmp(g_steps[i].At, g_want[i].At, 12)) Bad("step", i, g_steps[i].Kind);
    if (std::memcmp((char*)g_weather + 0x784, saved, 729 * 4)) Bad("saved answers of the camera", 0, 0);
}
static void SetUpRender()
{
    SetUp(0); SetThemes(); Fill(6000, 50); g_table[65] = (void*)SetTexture; g_table[100] = (void*)SetStream; g_table[104] = (void*)SetIndices; g_render[0x3cf0 / 4] = (unsigned long)&g_device; g_render[0x2814 / 4] = 1; g_render[0x2808 / 4] = 5;
    NEngineInternal::GPResourceManager = (CEngineResourceManager*)g_resources; NEngineInternal::GPRenderManager = (CRenderManager*)g_render; NEngineInternal::GPEnvironmentDef = (CEnvironmentDef*)g_def; NEngineInternal::GPCamera = (CEngineCamera*)g_camera; NEngineInternal::GPShaderRenderManager = (CShaderRenderManager*)g_shaders;
    g_resources[0x954 / 4] = (unsigned long)g_bank; g_bank[0x1e0 / 4] = (unsigned long)g_infos; g_bank[0x1e4 / 4] = (unsigned long)(g_infos + 8 * 0x2c / 4); g_def[0xf8 / 4] = 5; g_def[0xfc / 4] = 6;
    float* span = Setting(0xc0); span[0] = 6.0f; span[1] = 8.0f; span[2] = 4.0f; for (int i = 0; i < 81; ++i) { float* box = Setting(0xe8) + 3 * i; box[0] = 62.0f + i % 9 * 6.0f; box[1] = 94.0f + i / 9 * 8.0f; box[2] = 6.0f + i % 4; }
    float eye[3] = { 86.0f, 126.0f, 8.0f }; std::memcpy(g_camera + 0x54 / 4, eye, 12); for (int k = 0; k < 12; ++k) { ((float*)g_camera)[0x114 / 4 + k] = 200.0f + k; ((float*)g_camera)[0x144 / 4 + k] = 300.0f + k; }
    static const float sphere[3][4] = { { 80, 110, 8, 9 }, { 100, 140, 4, 12 }, { 70, 150, 20, 5 } }; FillMasks(); for (int m = 0; m < 3; ++m) std::memcpy(Mask(m), sphere[m], 16);
}
static void Lock(long* saved) { ((char*)g_weather)[0x114 + 6] = 1; for (int i = 0; i < 729; ++i) saved[i] = ((long*)((char*)g_weather + 0x784))[i] = i % 3 != 0; g_step_count = g_count = g_views = 0; }
static void Captured(int restored)                          // one bookmark on the state stack, the mask one place on, one restore
{
    if (g_render[(8 + 8 * 5) / 4] != (unsigned long)((char*)g_render + 0x3a24) || g_render[0x2814 / 4] != 2 || g_restored != restored) Bad("capture block", g_render[0x2814 / 4], g_restored);
    g_render[0x2814 / 4] = 1; g_render[0x2808 / 4] = 5;
}
'''
test('00b54890',['CEngineWeatherRenderer::RenderRain','Without the texture nothing is drawn, the captured states are restored all the same. With it: texture, buffers, 29 constants, and the walk over 81 boxes on nine levels','(camera with its saved answers, ground, masks; the unmasked boxes first, then the masked ones with the clipping shader). Then with locked boxes: the saved answers count.'],'@Rain@12',REN+'extern "C" void __fastcall Rain(void* renderer, int, const void* params);',
'''    SetUpRender(); static long saved[729]; float* s = Setting(0); s[0xc / 4] = 40.0f; s[8 / 4] = 15.0f; s[0x24 / 4] = 0.5f; s[0x28 / 4] = 3.0f; s[0x30 / 4] = 1.0f; s[0x4b4 / 4] = 0.25f; s[0x4e4 / 4] = 1.0f; s[0x4e8 / 4] = -2.0f; s[0x4ec / 4] = 3.0f; s[0x1c / 4] = 0.5f; s[0x4c0 / 4] = 12.5f; s[0x10 / 4] = 0.75f;
    for (int i = 0; i < 5; ++i) { s[0x508 / 4 + i] = 0.1f * (i + 1); s[0x51c / 4 + i] = 1.0f + i; }
    g_weather[(0xc + 4) / 4] = 0x1111; ((unsigned char*)g_weather)[0xc + 0x10] = 24; g_weather[(0x40 + 4) / 4] = 0x2222;
    Rain(g_weather, 0, 0); if (g_count || g_step_count || g_texture.Calls || g_stream.Calls) Bad("drawn without a texture", g_count, g_step_count); Captured(1);
    g_have = true; Rain(g_weather, 0, 0); Captured(2);
    if (g_asked != 2 || g_texture.Calls != 1 || g_texture.A != 0 || g_texture.B != 0x3333 || g_render[0x3cb8 / 4] != 1 || g_render[0x3d00 / 4] != 0x3333) Bad("texture", g_texture.A, g_texture.B);
    if (g_stream.Calls != 1 || g_stream.A != 0 || g_stream.B != 0x1111 || g_stream.C != 0 || g_stream.D != 24 || g_indices.Calls != 1 || g_indices.A != 0x2222 || g_render[0x3cf4 / 4] != (unsigned long)((char*)g_weather + 0x40)) Bad("buffers", g_stream.B, g_indices.A);
    if (g_count != 29) Bad("constants", g_count, 29);
    for (int c = 0; c < 3; ++c) { Want(c, 1 + c, 200 + c, 203 + c, 206 + c, 209 + c); Want(3 + c, 4 + c, 300 + c, 303 + c, 306 + c, 309 + c); }
    Want(6, 7, 0.5, 1.5, 40.0 / -25.0 + 1.0, 1.0 / 25.0); Want(7, 8, 0.5, -1.0, 1.5, 12.5); WantCommon(8, 9); for (int k = 0; k < 5; ++k) Want(24 + k, 25 + k, 0.1 * (k + 1), 1.0 + k, 0.75, 0.0);
    WantBoxes(40.0, 3, 0xe0, 0xd0, saved); Compare(saved);
    Lock(saved); Rain(g_weather, 0, 0); Captured(3); WantBoxes(40.0, 3, 0xe0, 0xd0, saved); Compare(saved); if (g_views) Bad("locked boxes: camera asked", g_views, 0);
    if (g_texture.Calls != 1 || g_stream.Calls != 2) Bad("texture bound twice", g_texture.Calls, g_stream.Calls);
''','land',RSTUB+'//@S ?GetVolumeTexture@CGraphicInfo@@QBE_NPAPAVCVolumeTexture@@K@Z @VolumeTexture@16\n',WR+LAND+CONST+RF+'''static bool g_have; static int g_asked; static unsigned long g_volume[4] = { 0, 0x3333, 0, 0 };
extern "C" bool __fastcall VolumeTexture(const void* info, int, void** texture, unsigned long frame) { ++g_asked; if (info != (char*)g_infos + 5 * 0x2c || frame != 0) Bad("graphic", frame, 0); if (g_have) *texture = g_volume; return g_have; }
''')
test('00b54e30',['CEngineWeatherRenderer::RenderSnow','First frame: the frame data is made and its loading begun; still loading: asked again; nothing is drawn either time. Loaded: the frame and its texture are marked as','used, a finer level is asked for, 25 constants (the wind between its limits), and the walk over 81 boxes on nine levels as for RenderRain; then with locked boxes.'],'@Snow@12',REN+'extern "C" void __fastcall Snow(void* renderer, int, const void* params);',
'''    SetUpRender(); static long saved[729]; float* s = Setting(0); s[0x3c / 4] = 40.0f; s[0x38 / 4] = 15.0f; s[0x40 / 4] = 0.75f; s[0x4c / 4] = 0.5f; s[0x50 / 4] = 0.01f; s[0x54 / 4] = 1.0f; s[0x58 / 4] = 0.1f; s[0x5c / 4] = 0.02f; s[0x60 / 4] = 4.0f; s[0x64 / 4] = 0.5f; s[0xcc / 4] = 3.0f; s[0xd0 / 4] = 1.0f; s[0xd4 / 4] = 2.0f; s[0x4c4 / 4] = 12.5f;
    for (int i = 0; i < 5; ++i) { s[0x530 / 4 + i] = 0.1f * (i + 1); s[0x544 / 4 + i] = 1.0f + i; }
    g_weather[(0x54 + 4) / 4] = 0x1111; ((unsigned char*)g_weather)[0x54 + 0x10] = 24; NEngineInternal::GPEngineEnvironment = (CEngineEnvironment*)g_wind; NEngineInternal::GPDisplayManager = (CDisplayManager*)g_display;
    float wind[3] = { 1.0f, 0.5f, -2.0f }; std::memcpy(g_wind + 0x61c / 4, wind, 12); float& speed = ((float*)g_wind)[0x640 / 4]; speed = 5.0f; g_display[0x1f8 / 4] = 10; g_display[0x200 / 4] = 490;
    g_infos[(6 * 0x2c + 0x28) / 4] = g_info_frame; g_info_frame[3] = (unsigned long)((char*)g_infos + 6 * 0x2c); g_infos[(6 * 0x2c + 0x20) / 4] = g_bank; g_bank[0x194 / 4] = 77; g_uses[0x10 / 4] = 0x5555; g_uses[0x2c / 4] = 9;
    Snow(g_weather, 0, 0); if (g_made != 1 || g_loads != 1 || g_info_frame[2] != (unsigned long)g_new || g_count || g_step_count || g_texture.Calls) Bad("first frame: data made, loading begun", g_made, g_loads); Captured(1);
    Snow(g_weather, 0, 0); if (g_made != 1 || g_loads != 2 || g_count || g_step_count || g_texture.Calls) Bad("still loading", g_made, g_loads); Captured(2);
    unsigned long* data = g_new; data[0x1c / 4] = (unsigned long)g_frame; g_frame[0] = 1; g_frame[2] = (unsigned long)g_d3d; g_d3d[0] = 0x3333; ((signed char*)data)[0x38] = 7; ((signed char*)data)[0x3a] = 127; data[2] = (unsigned long)g_uses; data[0x18 / 4] = 3; data[0x24 / 4] = (unsigned long)g_managed; g_managed[2] = (unsigned long)g_uses; g_managed[6] = 3;
    Snow(g_weather, 0, 0); Captured(3);
    if (g_loads != 3 || data[0x3c / 4] != 77 || ((signed char*)data)[0x3a] != 0 || g_frame[0] != 1) Bad("loaded: frame number, level, references", data[0x3c / 4], g_frame[0]);
    if (g_removed != 2 || g_inserted != 2 || data[0x18 / 4] != 9 || g_managed[6] != 9) Bad("both resources used in this frame", g_removed, g_inserted);
    if (g_texture.Calls != 1 || g_texture.A != 3 || g_texture.B != 0x3333 || g_render[0x3cb8 / 4] != 4 || g_render[0x3d0c / 4] != 0x3333) Bad("texture", g_texture.A, g_texture.B);
    if (g_stream.Calls != 1 || g_stream.A != 0 || g_stream.B != 0x1111 || g_stream.D != 24 || g_indices.Calls) Bad("buffer", g_stream.B, g_stream.D);
    if (g_render[0x2a9c / 4] != 1 || g_render[0x2ab0 / 4] != 1 || g_render[0x280c / 4] != 2) Bad("point sprites and point scale on", g_render[0x2a9c / 4], g_render[0x2ab0 / 4]);
    if (g_count != 25) Bad("constants", g_count, 25);
    Want(0, 1, 1.5, 0.75, -3.0, 12.5); Want(1, 2, 40.0 / -25.0 + 1.0, 1.0 / 25.0, 0.75, 0.0); Want(2, 3, 4.8, 1.0, 0.1, 0.02); Want(3, 4, 0.5, 4.0, 0.0, 0.0); WantCommon(4, 5); for (int k = 0; k < 5; ++k) Want(20 + k, 21 + k, 0.1 * (k + 1), 1.0 + k, 0.0, 0.0);
    WantBoxes(40.0, 4, 0xf8, 0xe8, saved); Compare(saved);
    Lock(saved); speed = 0.25f; Snow(g_weather, 0, 0); Captured(4); WantBoxes(40.0, 4, 0xf8, 0xe8, saved); Compare(saved); if (g_views) Bad("locked boxes: camera asked", g_views, 0);
    Want(0, 1, 0.5, 0.25, -1.0, 12.5); if (g_removed != 2 || g_texture.Calls != 1 || g_frame[0] != 1) Bad("second time in the same frame", g_removed, g_texture.Calls);      // the wind below its least speed
    speed = 1.0f; g_step_count = g_count = 0; Snow(g_weather, 0, 0); Want(0, 1, 1.0, 0.5, -2.0, 12.5);                                                                   // between the two limits
''','land',RSTUB+'''//@S ?ListInsert@CResource@@AAEXPAV1@0@Z @ListInsert@16
//@S ?ListRemove@CResource@@AAEXXZ @ListRemove@4
//@S ??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z @FrameData@12
//@S ?BeginLoading@CFrameData@CGraphicInfoFrame@@QAEXKK@Z @BeginLoading@16
''',WR+LAND+CONST+RF+'''static unsigned long g_wind[0x660 / 4], g_display[0x220 / 4], g_info_frame[4], g_frame[8], g_d3d[2], g_uses[0x30 / 4], g_managed[8]; static unsigned long* g_new; static int g_made, g_loads, g_removed, g_inserted;
extern "C" void* __fastcall FrameData(unsigned long* data, int, const void* info_frame) { std::memset(data, 0, 0x44); data[1] = 1; g_new = data; ++g_made; if (info_frame != g_info_frame) Bad("info frame", 0, 0); return data; }
extern "C" void __fastcall BeginLoading(void* data, int, unsigned long level, unsigned long flags) { ++g_loads; if (data != g_new || level || flags) Bad("loading", level, flags); }
extern "C" void __fastcall ListRemove(void* resource) { ++g_removed; if (resource != g_new && resource != g_managed) Bad("resource", 0, 0); }
extern "C" void __fastcall ListInsert(void*, int, void* before, void* after) { ++g_inserted; if (before != (void*)0x5555 || after != g_uses + 1) Bad("place in the list", 0, 0); }
''')
print(len(T),'tests')
