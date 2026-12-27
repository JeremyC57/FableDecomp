// Behaviour test for 0x00887830, CBlendedEnvironmentTheme::BlendTextureSets(from, to, result, blend). It links the row's object.
// The result holds from's textures and then to's; from's weights are scaled by 1 - blend and to's by blend, then the result is compacted to from's count.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@BlendSets@24=?BlendTextureSets@CBlendedEnvironmentTheme@NEnvironmentInternal@@QBEXABUCIDrawEnvironmentTextureSet@@0AAU3@M@Z")
#pragma comment(linker, "/alternatename:?resize@?$vector@JV?$allocator@J@std@@@std@@QAEXIABJ@Z=@ResizeLongs@16")
#pragma comment(linker, "/alternatename:?resize@?$vector@MV?$allocator@M@std@@@std@@QAEXIABM@Z=@ResizeFloats@16")
#pragma comment(linker, "/alternatename:?CompactTextureSet@CBlendedEnvironmentTheme@NEnvironmentInternal@@QBEXAAUCIDrawEnvironmentTextureSet@@J@Z=@Compact@16")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Set { long *First, *Last, *End; float *FirstBlend, *LastBlend, *EndBlend; };
extern "C" void __fastcall BlendSets(void* theme, int, const Set* from, const Set* to, Set* result, float blend);

static Set* g_result;
static void* g_theme;
static long g_textures[24], g_compacted;
static float g_blends[24];
static int g_steps, g_bad;
extern "C" void __fastcall ResizeLongs(long** array, int, unsigned long count, const long* value)
{
    if (array != &g_result->First || *value != 0 || g_steps++ != 0 || count > 22) g_bad = 1;
    for (unsigned long i = 0; i < count; ++i) g_textures[i] = 0;
    array[0] = g_textures; array[1] = array[2] = g_textures + count;
}
extern "C" void __fastcall ResizeFloats(float** array, int, unsigned long count, const float* value)
{
    if (array != &g_result->FirstBlend || *value != 0.0f || g_steps++ != 1 || count > 22) g_bad = 1;
    for (unsigned long i = 0; i < count; ++i) g_blends[i] = 0.0f;
    array[0] = g_blends; array[1] = array[2] = g_blends + count;
}
extern "C" void __fastcall Compact(void* theme, int, Set* set, long count) { if (theme != g_theme || set != g_result || g_steps++ != 2) g_bad = 1; g_compacted = count; }

static bool Run(int n)
{
    long a[12], b[12]; float x[12], y[12]; Set from, to, result; int theme;
    for (int i = 0; i < 12; ++i) { a[i] = 10 + i; b[i] = 30 + i; x[i] = 1.0f + i; y[i] = 0.5f * i; }
    from.First = a; from.Last = from.End = a + n; from.FirstBlend = x; from.LastBlend = from.EndBlend = x + n;
    to.First = b; to.Last = to.End = b + n; to.FirstBlend = y; to.LastBlend = to.EndBlend = y + n;
    std::memset(&result, 0, sizeof result);
    for (int i = 0; i < 24; ++i) { g_textures[i] = -5; g_blends[i] = -5.0f; }
    g_theme = &theme; g_result = &result; g_steps = 0; g_compacted = -1;
    BlendSets(&theme, 0, &from, &to, &result, 0.25f);
    if (g_bad || g_steps != 3 || g_compacted != n) return false;
    for (int i = 0; i < n; ++i)
        if (g_textures[i] != 10 + i || g_textures[n + i] != 30 + i || g_blends[i] != 0.75f * (1.0f + i) || g_blends[n + i] != 0.125f * i) return false;
    return g_textures[2 * n] == -5 && g_blends[2 * n] == -5.0f;
}

int main()
{
    for (int n = 0; n < 11; ++n) if (!Run(n)) { std::printf("00887830_TEST FAIL count %d\n", n); return 1; }      // the compiler does four at a time
    std::printf("00887830_TEST PASS\n");
    return 0;
}
