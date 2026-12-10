// Behaviour test for CEngineLandscapePatch::UpdateForeground (0x00BF4220), compiled from the row itself, with both the GEnableSIMD (shared
// SSE kernel) and the x87 distance paths. Box (0,0,0)-(10,10,10), camera (13,14,10): squared distance 25. ForegroundFadeEnd 6 puts the
// patch in range (25 < 36), 4 out of range (25 >= 16). Checked: a patch that is not needed returns SUCCESS untouched; in range it loads
// the foreground patch (FAILED: layer meshes and water buffers released, FAILED returned; LOADING returned as is), then its textures with
// the squared distance, and marks ForegroundCanDraw when the background is at full detail over MapX/MapY 16x16; a drawable patch with
// HasForegroundVB only refreshes its textures; leaving range releases the meshes, water buffers and loading patch and clears
// InForegroundRange / ForegroundCanDraw / TexturesLoaded, keeping the other bits.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/bf/CEngineLandscapePatch_UpdateForeground_00bf4220.cpp"
#undef private
#undef protected

bool GEnableSIMD;
CEngineCamera* NEngineInternal::GPCamera;
CEngineLandscapeRenderer* NEngineInternal::GPLandscapeRenderer;

static int g_load, g_tex, g_del, g_water, g_discard, g_full;
static LS_LOADING_STATUS g_loadResult;
static bool g_fullResult;
static float g_texDistance;
static long g_area[4];
static void* g_discarded;
static CCountedPointer<CBankFileAsyncEntry>* g_seenEntry;
LS_LOADING_STATUS CEngineLandscapePatch::LoadForegroundPatch(CCountedPointer<CBankFileAsyncEntry> async_entry)
{
    ++g_load; return g_loadResult;
}
bool CEngineLandscapePatch::LoadTextures(float distance_from_camera_squared)
{
    ++g_tex; g_texDistance = distance_from_camera_squared; TexturesLoaded = true; return true;
}
void CEngineLandscapePatch::DeleteLayerMeshes() { ++g_del; }
void CWaterPatchMesh::ReleaseBuffers() { ++g_water; }
void FABLE_FASTCALL CBankFileAsyncData::DiscardAsyncData(CCountedPointer<CBankFileAsyncData>& data) { ++g_discard; g_discarded = &data; }
bool CEngineLandscapeMap::IsBackgroundAtFullDetailInArea(long x, long y, long width, long height) const
{
    ++g_full; g_area[0] = x; g_area[1] = y; g_area[2] = width; g_area[3] = height; return g_fullResult;
}

static double g_camera[0x60 / 8], g_renderer[0x620 / 8], g_patchStore[72 / 8];
static int g_waterObj;
static void World(float fade_end, bool simd)
{
    memset(g_camera, 0, sizeof(g_camera)); memset(g_renderer, 0, sizeof(g_renderer));
    float cam[3] = { 13.0f, 14.0f, 10.0f };
    memcpy((char*)g_camera + 0x54, cam, 12);
    memcpy((char*)g_renderer + 0x618, &fade_end, 4);
    NEngineInternal::GPCamera = (CEngineCamera*)g_camera;
    NEngineInternal::GPLandscapeRenderer = (CEngineLandscapeRenderer*)g_renderer;
    GEnableSIMD = simd;
    g_load = g_tex = g_del = g_water = g_discard = g_full = 0;
    g_loadResult = LS_LOADING_STATUS_SUCCESS; g_fullResult = true; g_texDistance = -1.0f; g_discarded = 0;
    memset(g_area, 0, sizeof(g_area));
}
static CEngineLandscapePatch* Patch(unsigned char flags, long file_size, bool water)
{
    memset(g_patchStore, 0, sizeof(g_patchStore));
    unsigned char* p = (unsigned char*)g_patchStore;
    float box[6] = { 0.0f, 0.0f, 0.0f, 10.0f, 10.0f, 10.0f };
    memcpy(p + 32, box, 24);
    memcpy(p + 28, &file_size, 4);
    void* w = water ? (void*)&g_waterObj : (void*)0;
    memcpy(p + 20, &w, 4);
    unsigned short mx = 7, my = 9;
    memcpy(p + 56, &mx, 2); memcpy(p + 58, &my, 2);
    void* map = (void*)0x1000;
    memcpy(p + 4, &map, 4);
    p[0x3C] = flags;
    return (CEngineLandscapePatch*)g_patchStore;
}
static unsigned char Flags(CEngineLandscapePatch* p) { return ((unsigned char*)p)[0x3C]; }
static LS_LOADING_STATUS Run(CEngineLandscapePatch* p)
{
    CCountedPointer<CBankFileAsyncEntry> entry;
    return p->UpdateForeground(entry);
}

static int Pass(bool simd)
{
    int fail = 0;
    CEngineLandscapePatch* p;
    // 1. not needed: SUCCESS, nothing touched.
    World(6.0f, simd); p = Patch(0x0F, 100, true);
    if (Run(p) != LS_LOADING_STATUS_SUCCESS || Flags(p) != 0x0F || g_load || g_tex || g_del || g_water || g_discard || g_full) fail |= 1;
    // 2. in range, the foreground patch load fails.
    World(6.0f, simd); p = Patch(0x10, 100, true); g_loadResult = LS_LOADING_STATUS_FAILED;
    if (Run(p) != LS_LOADING_STATUS_FAILED || Flags(p) != 0x18 || g_load != 1 || g_del != 1 || g_water != 1 || g_tex || g_full) fail |= 2;
    // 3. still loading (no water patch).
    World(6.0f, simd); p = Patch(0x10, 100, false); g_loadResult = LS_LOADING_STATUS_LOADING;
    if (Run(p) != LS_LOADING_STATUS_LOADING || Flags(p) != 0x18 || g_load != 1 || g_del || g_water || g_tex) fail |= 4;
    // 4. loaded: textures loaded with the distance, drawable once the background is at full detail.
    World(6.0f, simd); p = Patch(0x10, 100, true);
    if (Run(p) != LS_LOADING_STATUS_SUCCESS || Flags(p) != 0x1D || g_load != 1 || g_tex != 1 || g_texDistance != 25.0f
        || g_full != 1 || g_area[0] != 7 || g_area[1] != 9 || g_area[2] != 16 || g_area[3] != 16) fail |= 8;
    // 5. HasForegroundVB, no file data: no patch load; background not at full detail: not drawable.
    World(6.0f, simd); p = Patch(0x12, 0, true); g_fullResult = false;
    if (Run(p) != LS_LOADING_STATUS_SUCCESS || Flags(p) != 0x1B || g_load || g_tex != 1 || g_full != 1) fail |= 16;
    // 6. drawable with HasForegroundVB: textures refreshed only; without it: nothing.
    World(6.0f, simd); p = Patch(0x17, 100, true);
    if (Run(p) != LS_LOADING_STATUS_SUCCESS || Flags(p) != 0x1F || g_tex != 1 || g_texDistance != 25.0f || g_load || g_full) fail |= 32;
    World(6.0f, simd); p = Patch(0x15, 100, true);
    if (Run(p) != LS_LOADING_STATUS_SUCCESS || Flags(p) != 0x1D || g_tex || g_load || g_full) fail |= 64;
    // 7. leaving range: meshes, water buffers and loading patch released, bits 3/2/0 cleared, the rest kept.
    World(4.0f, simd); p = Patch(0xFF, 100, true);
    if (Run(p) != LS_LOADING_STATUS_SUCCESS || Flags(p) != 0xF2 || g_del != 1 || g_water != 1 || g_discard != 1
        || g_discarded != (char*)p + 64 || g_tex || g_load) fail |= 128;
    // 8. leaving range without file data or water: only the loading patch released.
    World(4.0f, simd); p = Patch(0x18, 0, false);
    if (Run(p) != LS_LOADING_STATUS_SUCCESS || Flags(p) != 0x10 || g_del || g_water || g_discard != 1) fail |= 256;
    // 9. out of range and not in range before: nothing.
    World(4.0f, simd); p = Patch(0x15, 100, true);
    if (Run(p) != LS_LOADING_STATUS_SUCCESS || Flags(p) != 0x15 || g_del || g_water || g_discard || g_tex || g_load) fail |= 512;
    return fail;
}

int main()
{
    int x87 = Pass(false), sse = Pass(true);
    if (x87 || sse) { printf("LANDSCAPE_PATCH_UPDATE_FOREGROUND_TEST FAIL x87=%d sse=%d\n", x87, sse); return 1; }
    printf("LANDSCAPE_PATCH_UPDATE_FOREGROUND_TEST PASS\n");
    return 0;
}
