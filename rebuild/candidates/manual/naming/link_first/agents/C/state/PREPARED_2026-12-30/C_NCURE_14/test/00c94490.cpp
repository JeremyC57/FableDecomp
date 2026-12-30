// Links the row's object: _vp_quantize_couple_memo(block, global, look, mapping, spectra), libvorbis psy.c. One row per coupling step from the block's memory: below the point limit of the block kind (blob 7) the dipole length of magnitude and
// angle value, above it the round length, each with the sign of the larger part. The block's allocator is bound here. The values are 3 : 4 : 5 triples, so the round length is exact; the dipole length is compared with the root in double.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
#include <cmath>
static float g_memory[4096]; static int g_used = 0, g_blocks = 0; static char g_block;
extern "C" void* __fastcall Alloc(void* block, long bytes) { CHECK(block == &g_block && bytes % 4 == 0 && g_used + bytes / 4 <= 4096); void* p = g_memory + g_used; g_used += bytes / 4; ++g_blocks; return p; }
struct PsyInfo { int Kind; }; struct Look { int n; PsyInfo* vi; }; struct Mapping { int a[1 + 256 + 16 + 16]; int Steps; int Magnitude[256], Angle[256]; };
extern "C" float** __fastcall Row(void* block, const void* global, const Look* look, const Mapping* mapping, float** spectra);
#pragma comment(linker, "/alternatename:@Row@20=@_vp_quantize_couple_memo@20")
#pragma comment(linker, "/alternatename:@_vorbis_block_alloc@8=@Alloc@8")
static double Sign(double a, double b) { return a > 0 ? (b > 0 || a > -b ? 1 : -1) : (b < 0 || -a > b ? -1 : 1); }
int main()
{
    static const float values[9] = { 0, 3, 4, -3, -4, 5, -5, 12, -12 }; static float data[4][81]; float* spectra[4]; int i, j, steps, n, limit, kind; static Mapping mapping; static int global[200];
    for (i = 0; i < 4; ++i) { spectra[i] = data[i]; for (j = 0; j < 81; ++j) data[i][j] = values[(i & 1 ? j / 9 : j % 9)] * (i / 2 + 1); }
    for (i = 0; i < 289; ++i) ((int*)&mapping)[i] = 99; for (i = 0; i < 256; ++i) { mapping.Magnitude[i] = (i % 2) * 2; mapping.Angle[i] = i == 2 ? 3 : (i % 2) * 2 + 1; }
    for (steps = 0; steps < 4; ++steps) for (n = 0; n <= 81; n += 27) for (limit = -1; limit <= 81; limit += 41) for (kind = 0; kind < 2; ++kind) {
        if (limit > n) continue; for (i = 0; i < 200; ++i) global[i] = 5; global[33 + 15 * kind + 7] = limit; PsyInfo info; info.Kind = kind; Look look; look.n = n; look.vi = &info; mapping.Steps = steps; g_used = g_blocks = 0; std::memset(g_memory, 0x5A, sizeof(g_memory));
        float** r = Row(&g_block, global, &look, &mapping, spectra); CHECK((void*)r == g_memory && g_blocks == steps + 1 && g_used == steps + steps * n);
        for (i = 0; i < steps; ++i) { CHECK(r[i] == g_memory + steps + i * n); for (j = 0; j < n; ++j) { double a = data[mapping.Magnitude[i]][j], b = data[mapping.Angle[i]][j]; double d = a * b < 0 || (a <= 0 && b >= 0) || (a > 0 && b <= 0) ? a * a - b * b : a * a + b * b; double want = j < limit ? std::sqrt(d < 0 ? -d : d) : std::sqrt(a * a + b * b); float rounded = (float)(Sign(a, b) * want); CHECK(r[i][j] == rounded); } }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00c94490_TEST PASS\n");
    return 0;
}
