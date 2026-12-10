// Behaviour test for CEngineLandscapeRenderer::BuildThemes (0x00B687D0), compiled from the row itself over the shared headers.
// Checked: the theme vector is resized to GetNoInstantiatedDefsOfType("ENGINE_THEME") (growing appends default CLandscapeTheme elements
// through _M_fill_insert at end(); shrinking drops the tail); element 0 is left as the default theme; for each class index 1..n-1 the
// ENGINE_THEME def is fetched by GetPDefFromClassIndex and its six texture ids, water height / type and self illumination are copied, the
// four min mipmaps are zeroed and, for each texture whose max size is positive, set to GFGetTopBit(terrain texture width / max size)
// (a quotient of 0 gives -1); every def handle is released (reference counts return to their start value).
// The renderer, resource manager, terrain bank, frames and defs are raw memory laid out as retail reads them.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/b6/CEngineLandscapeRenderer_BuildThemes_00b687d0.cpp"
#undef private
#undef protected

namespace NEngineInternal { CEngineResourceManager* GPResourceManager; const CDefinitionManager* GPDefinitionManager; }

// Test double for the declaration-only STLport _M_fill_insert (FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY): resize only appends.
static int g_fillCalls, g_fillNotAtEnd;
static unsigned long g_fillCount;
static CLandscapeTheme g_fillValue;
namespace std {
template<class _Tp, class _Alloc> void vector<_Tp, _Alloc>::_M_fill_insert(iterator position, size_type n, const _Tp& x)
{
    ++g_fillCalls; g_fillCount = n; memcpy(&g_fillValue, &x, sizeof(g_fillValue));
    if (position != this->_M_finish) ++g_fillNotAtEnd;
    size_type old = (size_type)(this->_M_finish - this->_M_start);
    _Tp* p = (_Tp*)operator new((old + n) * sizeof(_Tp));
    if (old) memcpy(p, this->_M_start, old * sizeof(_Tp));
    for (size_type i = 0; i < n; ++i) memcpy(p + old + i, &x, sizeof(_Tp));
    this->_M_start = p; this->_M_finish = p + old + n; this->_M_end_of_storage._M_data = p + old + n;
}
}

static const char* g_lastText;
static int g_badTypeName, g_countCalls, g_defCalls;
static long g_defCount;
static long g_defIndex[8];
static unsigned char g_defs[4][sizeof(CEngineThemeDef) + 16];
static unsigned char g_resource[0x1000], g_bank[0x200], g_entries[4][0x2c], g_frames[4][0x10], g_headers[4][0x10];

CCharString::CCharString(const char* text, long) { g_lastText = text; memset(this, 0, sizeof(*this)); }
CCharString::~CCharString() { }
long CDefinitionManager::GetNoInstantiatedDefsOfType(const CCharString&) const
{
    ++g_countCalls; if (!g_lastText || strcmp(g_lastText, "ENGINE_THEME") != 0) ++g_badTypeName;
    return g_defCount;
}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromClassIndex(const CCharString&, long index) const
{
    if (!g_lastText || strcmp(g_lastText, "ENGINE_THEME") != 0) ++g_badTypeName;
    if (g_defCalls < 8) g_defIndex[g_defCalls] = index;
    ++g_defCalls;
    CDefPointer<const CDefClassBase> result;
    result.Object = (CDefPointeeBase*)g_defs[index];
    ++result.Object->IVRefCount;
    return result;
}

static CEngineThemeDef* Def(int i) { return (CEngineThemeDef*)g_defs[i]; }
static void SetWidth(int texture, unsigned short width) { memcpy(g_headers[texture] + 6, &width, 2); }
static unsigned long RefCount(int i) { return ((CDefPointeeBase*)g_defs[i])->IVRefCount; }
static int Fail(int code) { printf("LANDSCAPE_RENDERER_BUILD_THEMES_TEST FAIL %d\n", code); return 1; }

static void SetUp()
{
    memset(g_resource, 0, sizeof(g_resource)); memset(g_bank, 0, sizeof(g_bank)); memset(g_defs, 0, sizeof(g_defs));
    NEngineInternal::GPResourceManager = (CEngineResourceManager*)g_resource;
    NEngineInternal::GPDefinitionManager = (const CDefinitionManager*)g_bank;    // any non-null object: every member used is a test double
    *(void**)(g_resource + 0x954) = g_bank;                                       // terrain bank
    *(void**)(g_bank + 0x1e0) = g_entries;
    *(void**)(g_bank + 0x1e4) = g_entries[4];
    for (int e = 0; e < 4; ++e) { *(void**)(g_entries[e] + 0x28) = g_frames[e]; *(void**)(g_frames[e] + 0xc) = g_headers[e]; }
    SetWidth(0, 16); SetWidth(1, 256); SetWidth(2, 512); SetWidth(3, 64);
    for (int d = 0; d < 4; ++d) ((CDefPointeeBase*)g_defs[d])->IVRefCount = 1;
    g_fillCalls = g_fillNotAtEnd = g_badTypeName = g_countCalls = g_defCalls = 0; g_fillCount = 0; g_lastText = 0;
}

int main()
{
    static unsigned char rendererStore[sizeof(CEngineLandscapeRenderer)];
    memset(rendererStore, 0, sizeof(rendererStore));
    CEngineLandscapeRenderer* renderer = (CEngineLandscapeRenderer*)rendererStore;

    // Case 1: three themes from empty; def 1 has every max size set, def 2 none.
    SetUp();
    g_defCount = 3;
    CEngineThemeDef* d1 = Def(1);
    d1->BaseTexture = 1; d1->BackgroundTexture = 11; d1->CliffBaseTexture = 2; d1->CliffBackgroundTexture = 12;
    d1->BaseBumpMap = 3; d1->CliffBumpMap = 0;
    d1->BaseTextureMaxSize = 64;        // 256 / 64 = 4 -> 2
    d1->CliffTextureMaxSize = 128;      // 512 / 128 = 4 -> 2
    d1->BaseBumpMapMaxSize = 8;         // 64 / 8 = 8 -> 3
    d1->CliffBumpMapMaxSize = 32;       // 16 / 32 = 0 -> -1
    d1->BaseTextureSelfIllumination = 0.25f; d1->CliffTextureSelfIllumination = 0.75f; d1->WaterHeight = 3.5f;
    d1->WaterType = (EWaterType)2;
    CEngineThemeDef* d2 = Def(2);
    d2->BaseTexture = 2; d2->BackgroundTexture = 21; d2->CliffBaseTexture = 3; d2->CliffBackgroundTexture = 22;
    d2->BaseBumpMap = 1; d2->CliffBumpMap = 2; d2->WaterHeight = -1.0f; d2->WaterType = (EWaterType)1;
    d2->BaseTextureSelfIllumination = 1.0f; d2->CliffTextureSelfIllumination = 0.5f;
    renderer->BuildThemes();
    if (g_countCalls != 1 || g_badTypeName) return Fail(1);
    if (renderer->LandscapeThemes.size() != 3 || g_fillCalls != 1 || g_fillCount != 3 || g_fillNotAtEnd) return Fail(2);
    if (g_fillValue.BaseTexture || g_fillValue.BackgroundBaseTexture || g_fillValue.CliffTexture || g_fillValue.BackgroundCliffTexture ||
        g_fillValue.BaseBumpMap || g_fillValue.CliffBumpMap || g_fillValue.WaterHeight != 0.0f || g_fillValue.WaterType != 0) return Fail(3);
    if (g_defCalls != 2 || g_defIndex[0] != 1 || g_defIndex[1] != 2) return Fail(4);
    const CLandscapeTheme& t0 = renderer->LandscapeThemes[0];
    if (t0.BaseTexture || t0.CliffTexture || t0.CliffBumpMap || t0.WaterHeight != 0.0f || t0.WaterType != 0) return Fail(5);
    const CLandscapeTheme& t1 = renderer->LandscapeThemes[1];
    if (t1.BaseTexture != 1 || t1.BackgroundBaseTexture != 11 || t1.CliffTexture != 2 || t1.BackgroundCliffTexture != 12 ||
        t1.BaseBumpMap != 3 || t1.CliffBumpMap != 0) return Fail(6);
    if (t1.WaterHeight != 3.5f || t1.WaterType != 2 || t1.BaseSelfIllumination != 0.25f || t1.CliffSelfIllumination != 0.75f) return Fail(7);
    if (t1.BaseTextureMinMipMap != 2 || t1.CliffTextureMinMipMap != 2 || t1.BaseBumpMapMinMipMap != 3 || t1.CliffBumpMapMinMipMap != -1)
        return Fail(8);
    const CLandscapeTheme& t2 = renderer->LandscapeThemes[2];
    if (t2.BaseTexture != 2 || t2.BackgroundBaseTexture != 21 || t2.CliffTexture != 3 || t2.BackgroundCliffTexture != 22 ||
        t2.BaseBumpMap != 1 || t2.CliffBumpMap != 2 || t2.WaterHeight != -1.0f || t2.WaterType != 1) return Fail(9);
    if (t2.BaseSelfIllumination != 1.0f || t2.CliffSelfIllumination != 0.5f) return Fail(10);
    if (t2.BaseTextureMinMipMap || t2.CliffTextureMinMipMap || t2.BaseBumpMapMinMipMap || t2.CliffBumpMapMinMipMap) return Fail(11);
    if (RefCount(1) != 1 || RefCount(2) != 1) return Fail(12);

    // Case 2: rebuild with two themes: the vector shrinks (no fill) and theme 1 is rebuilt from the changed def, min mipmaps recomputed.
    SetUp();
    g_defCount = 2;
    d1 = Def(1);
    d1->BaseTexture = 3; d1->CliffBaseTexture = 1; d1->BaseBumpMap = 2; d1->CliffBumpMap = 0; d1->WaterType = (EWaterType)0;
    d1->BaseTextureMaxSize = 0; d1->CliffTextureMaxSize = 64; d1->BaseBumpMapMaxSize = -4; d1->CliffBumpMapMaxSize = 2;
    renderer->LandscapeThemes[1].BaseTextureMinMipMap = 77;            // stale: zeroed because the max size is 0
    renderer->BuildThemes();
    if (renderer->LandscapeThemes.size() != 2 || g_fillCalls != 0 || g_defCalls != 1 || g_defIndex[0] != 1 || g_badTypeName) return Fail(13);
    const CLandscapeTheme& u1 = renderer->LandscapeThemes[1];
    if (u1.BaseTexture != 3 || u1.CliffTexture != 1 || u1.BaseBumpMap != 2 || u1.CliffBumpMap != 0 || u1.WaterType != 0) return Fail(14);
    if (u1.BaseTextureMinMipMap != 0 || u1.CliffTextureMinMipMap != 2 || u1.BaseBumpMapMinMipMap != 0 || u1.CliffBumpMapMinMipMap != 3)
        return Fail(15);                                               // 256 / 64 = 4 -> 2 ; negative max size skipped ; 16 / 2 = 8 -> 3
    if (RefCount(1) != 1) return Fail(16);

    // Case 3: a single theme: no def is fetched.
    SetUp();
    g_defCount = 1;
    renderer->BuildThemes();
    if (renderer->LandscapeThemes.size() != 1 || g_defCalls != 0 || g_countCalls != 1) return Fail(17);

    printf("LANDSCAPE_RENDERER_BUILD_THEMES_TEST PASS\n");
    return 0;
}
