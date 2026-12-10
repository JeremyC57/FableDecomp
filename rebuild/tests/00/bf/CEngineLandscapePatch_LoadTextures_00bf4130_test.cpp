// Behaviour test for CEngineLandscapePatch::LoadTextures (0x00BF4130), compiled from the row itself. A patch whose textures are not yet
// known loaded checks every fast-access terrain texture (main graphic bank +0x954, CGraphicInfo vector +0x1E0/+0x1E4 of 0x2C-byte entries,
// frame array +0x28, frame Data +8, Data's frame initialised +0x1C): TexturesLoaded ends set only when all are loaded. A patch already
// marked loaded skips the check. Either way the ids, count and distance go to CEngineLandscapeRenderer::AddFrameForegroundTexturesUsed,
// and the other flag bits are kept.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/bf/CEngineLandscapePatch_LoadTextures_00bf4130.cpp"
#undef private
#undef protected

CEngineResourceManager* NEngineInternal::GPResourceManager;
CEngineLandscapeRenderer* NEngineInternal::GPLandscapeRenderer;

static int g_addCalls;
static const unsigned short* g_ids;
static long g_count;
static float g_distance;
static CEngineLandscapeRenderer* g_renderer;
void CEngineLandscapeRenderer::AddFrameForegroundTexturesUsed(const unsigned short* textures, long count, float priority)
{
    ++g_addCalls; g_ids = textures; g_count = count; g_distance = priority; g_renderer = this;
}

static unsigned char g_manager[0x958], g_bank[0x1E8], g_infos[3 * 0x2C], g_frames[3][0x10], g_data[3][0x44];
static double g_patchStore[72 / 8], g_rendererStore[8];
static void Put(void* at, const void* value) { memcpy(at, &value, 4); }

static void World(int loaded0, int loaded1, int loaded2)
{
    memset(g_manager, 0, sizeof(g_manager)); memset(g_bank, 0, sizeof(g_bank)); memset(g_infos, 0, sizeof(g_infos));
    memset(g_frames, 0, sizeof(g_frames)); memset(g_data, 0, sizeof(g_data));
    Put(g_manager + 0x954, g_bank);
    Put(g_bank + 0x1E0, g_infos); Put(g_bank + 0x1E4, g_infos + sizeof(g_infos));
    int loaded[3] = { loaded0, loaded1, loaded2 };
    for (int i = 0; i < 3; i++) {
        Put(g_infos + i * 0x2C + 0x28, g_frames[i]);
        if (loaded[i] >= 0) Put(g_frames[i] + 8, g_data[i]);         // -1: no frame data at all
        Put(g_data[i] + 0x1C, loaded[i] > 0 ? (void*)g_data : (void*)0);
    }
    NEngineInternal::GPResourceManager = (CEngineResourceManager*)g_manager;
    NEngineInternal::GPLandscapeRenderer = (CEngineLandscapeRenderer*)g_rendererStore;
    g_addCalls = 0; g_ids = 0; g_count = 0; g_distance = 0.0f; g_renderer = 0;
}
static CEngineLandscapePatch* Patch(unsigned short* ids, unsigned short count, unsigned char flags)
{
    memset(g_patchStore, 0xCD, sizeof(g_patchStore));
    unsigned char* p = (unsigned char*)g_patchStore;
    memcpy(p + 12, &ids, 4); memcpy(p + 16, &count, 2); p[0x3C] = flags;
    return (CEngineLandscapePatch*)g_patchStore;
}
static int Reported(const unsigned short* ids, long count, float distance)
{
    return g_addCalls == 1 && g_ids == ids && g_count == count && g_distance == distance
        && g_renderer == (CEngineLandscapeRenderer*)g_rendererStore;
}

int main()
{
    int fail = 0;
    unsigned short ids[3] = { 2, 0, 1 };
    // 1. all three loaded: TexturesLoaded set, other bits (0xF6 pattern) kept.
    World(1, 1, 1);
    CEngineLandscapePatch* p = Patch(ids, 3, 0xF6);
    bool r = p->LoadTextures(12.5f);
    if (!r || ((unsigned char*)p)[0x3C] != 0xF7 || !Reported(ids, 3, 12.5f)) { printf("case1 fail\n"); fail = 1; }
    // 2. one not initialised: TexturesLoaded clear.
    World(1, 0, 1);
    p = Patch(ids, 3, 0x10);
    r = p->LoadTextures(3.0f);
    if (r || ((unsigned char*)p)[0x3C] != 0x10 || !Reported(ids, 3, 3.0f)) { printf("case2 fail\n"); fail = 1; }
    // 3. one frame without data: TexturesLoaded clear.
    World(-1, 1, 1);
    p = Patch(ids, 3, 0x00);
    r = p->LoadTextures(7.0f);
    if (r || ((unsigned char*)p)[0x3C] != 0x00 || !Reported(ids, 3, 7.0f)) { printf("case3 fail\n"); fail = 1; }
    // 4. already marked loaded: no texture is consulted (none would pass), the flag stays set.
    World(0, 0, 0);
    p = Patch(ids, 3, 0x01);
    r = p->LoadTextures(1.0f);
    if (!r || ((unsigned char*)p)[0x3C] != 0x01 || !Reported(ids, 3, 1.0f)) { printf("case4 fail\n"); fail = 1; }
    // 5. no textures: loaded at once.
    World(0, 0, 0);
    p = Patch(ids, 0, 0x08);
    r = p->LoadTextures(2.0f);
    if (!r || ((unsigned char*)p)[0x3C] != 0x09 || !Reported(ids, 0, 2.0f)) { printf("case5 fail\n"); fail = 1; }
    if (fail) { printf("LOADTEXTURES_TEST FAIL\n"); return 1; }
    printf("LOADTEXTURES_TEST PASS\n");
    return 0;
}
