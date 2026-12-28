// Behaviour test for 0x00B54E30, CEngineWeatherRenderer::RenderSnow. It links the row's object.
// First frame: the frame data is made and its loading begun; still loading: asked again; nothing is drawn either time. Loaded: the frame and its texture are marked as
// used, a finer level is asked for, 25 constants (the wind between its limits), and the walk over 81 boxes on nine levels as for RenderRain; then with locked boxes.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Snow@12=?RenderSnow@CEngineWeatherRenderer@@AAEXABVCEngineComponentRenderParams@@@Z")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKMMMM@Z=@SetFloats@28")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKABVC3DVector@@M@Z=@SetVector@20")
#pragma comment(linker, "/alternatename:?ClipBox@CEngineCamera@@QBE_NABVCMatrix3x4@@@Z=@ClipBox@12")
#pragma comment(linker, "/alternatename:?GetBoxBoundingSphereRadiusSquared@CEngineWeatherRenderer@@ABEMXZ=@RadiusSquared@4")
#pragma comment(linker, "/alternatename:?ApplyVertexShader@CShaderRenderManager@@QAEXABVCVertexShader@@_N@Z=@ApplyVertex@16")
#pragma comment(linker, "/alternatename:?ApplyPixelShader@CShaderRenderManager@@QAEXABVCPixelShader@@@Z=@ApplyPixel@12")
#pragma comment(linker, "/alternatename:?RenderRainBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z=@RainBox@12")
#pragma comment(linker, "/alternatename:?RenderSnowBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z=@SnowBox@12")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=@Restore@4")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_g_state_manager")
#pragma comment(linker, "/alternatename:?ListInsert@CResource@@AAEXPAV1@0@Z=@ListInsert@16")
#pragma comment(linker, "/alternatename:?ListRemove@CResource@@AAEXXZ=@ListRemove@4")
#pragma comment(linker, "/alternatename:??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z=@FrameData@12")
#pragma comment(linker, "/alternatename:?BeginLoading@CFrameData@CGraphicInfoFrame@@QAEXKK@Z=@BeginLoading@16")
#pragma comment(linker, "/alternatename:?Uninitialise@CGraphicFrameData@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetVolumeTexture@CGraphicInfo@@QBE_NPAPAVCVolumeTexture@@K@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
class CEngineResourceManager; class CRenderManager; class CEnvironmentDef; class CEngineCamera; class CEngineEnvironment; class CDisplayManager; class CShaderRenderManager;
namespace NEngineInternal { CEngineResourceManager* GPResourceManager; CRenderManager* GPRenderManager; const CEnvironmentDef* GPEnvironmentDef; CEngineCamera* GPCamera; CEngineEnvironment* GPEngineEnvironment; CDisplayManager* GPDisplayManager; CShaderRenderManager* GPShaderRenderManager; }
extern "C" void __fastcall Snow(void* renderer, int, const void* params);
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
struct Constant { const void* Manager; long Index; float V[4]; };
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
static unsigned long g_render[0x3f00 / 4], g_camera[0x228 / 4], g_resources[0x31e0 / 4], g_bank[0x30c / 4], g_def[0x200 / 4], g_shaders[4]; static void* g_infos[8 * 0x2c / 4]; static int g_restored;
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
static unsigned long g_wind[0x660 / 4], g_display[0x220 / 4], g_info_frame[4], g_frame[8], g_d3d[2], g_uses[0x30 / 4], g_managed[8]; static unsigned long* g_new; static int g_made, g_loads, g_removed, g_inserted;
extern "C" void* __fastcall FrameData(unsigned long* data, int, const void* info_frame) { std::memset(data, 0, 0x44); data[1] = 1; g_new = data; ++g_made; if (info_frame != g_info_frame) Bad("info frame", 0, 0); return data; }
extern "C" void __fastcall BeginLoading(void* data, int, unsigned long level, unsigned long flags) { ++g_loads; if (data != g_new || level || flags) Bad("loading", level, flags); }
extern "C" void __fastcall ListRemove(void* resource) { ++g_removed; if (resource != g_new && resource != g_managed) Bad("resource", 0, 0); }
extern "C" void __fastcall ListInsert(void*, int, void* before, void* after) { ++g_inserted; if (before != (void*)0x5555 || after != g_uses + 1) Bad("place in the list", 0, 0); }

int main()
{
    SetUpRender(); static long saved[729]; float* s = Setting(0); s[0x3c / 4] = 40.0f; s[0x38 / 4] = 15.0f; s[0x40 / 4] = 0.75f; s[0x4c / 4] = 0.5f; s[0x50 / 4] = 0.01f; s[0x54 / 4] = 1.0f; s[0x58 / 4] = 0.1f; s[0x5c / 4] = 0.02f; s[0x60 / 4] = 4.0f; s[0x64 / 4] = 0.5f; s[0xcc / 4] = 3.0f; s[0xd0 / 4] = 1.0f; s[0xd4 / 4] = 2.0f; s[0x4c4 / 4] = 12.5f;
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
    if (g_bad) { std::printf("00b54e30_TEST FAIL\n"); return 1; }
    std::printf("00b54e30_TEST PASS\n"); return 0;
}
