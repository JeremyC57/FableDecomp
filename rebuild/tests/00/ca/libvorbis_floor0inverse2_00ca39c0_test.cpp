// Behaviour test for 0x00CA39C0 floor0_inverse2(vb, look, memo, out) of floor0.c, with the map made on the first use of a block size, linked with the row object.
#include <cstdio>
#include <cmath>
struct vorbis_info { int version, channels; long rate, bitrate[4]; void* codec_setup; };
struct vorbis_dsp_state { int analysisp; vorbis_info* vi; };
struct vorbis_block { float** pcm; long opb[5]; long lW, W, nW; int pcmend, mode, eofflag; __int64 granulepos, sequence; vorbis_dsp_state* vd; };
struct vorbis_info_floor0 { int order; long rate, barkmap; int ampbits, ampdB, numbooks, books[16]; float lessthan, greaterthan; };
struct vorbis_look_floor0 { int ln, m; int** linearmap; int n[2]; vorbis_info_floor0* vi; long bits, frames; };
static int g_calls = 0; static bool g_args = false; static float* g_curve; static int* g_map; static float* g_lsp;
extern "C" void __fastcall vorbis_lsp_to_curve(float* curve, int* map, int n, int ln, float* lsp, int m, float amp, float ampoffset)   // stub
{
    ++g_calls; g_args = curve == g_curve && map == g_map && n == 128 && ln == 50 && lsp == g_lsp && m == 2 && amp == 7.5f && ampoffset == 100.0f;
}
static int g_malloc = 0; static unsigned int g_size = 0; static int g_block[200];
static void* __cdecl Malloc(unsigned int size) { ++g_malloc; g_size = size; return g_block; }
static double __cdecl Floor(double x) { return floor(x); }
extern "C" void* (__cdecl* _imp__malloc)(unsigned int) = Malloc;      // the imports the row calls through
extern "C" double (__cdecl* _imp__floor)(double) = Floor;
extern "C" int __fastcall floor0_inverse2(vorbis_block* vb, void* i, void* memo, float* out);

static double Bark(double n) { return 13.1 * atan(.00074 * n) + 2.24 * atan(n * n * 1.85e-8) + 1e-4 * n; }

int main()
{
    static long setup[2] = { 64, 256 }; static vorbis_info vi; static vorbis_dsp_state vd; static vorbis_block vb;
    static vorbis_info_floor0 info; static vorbis_look_floor0 look; int* maps[2] = { 0, 0 }; float lsp[3] = { 0.1f, 0.2f, 7.5f }, out[130]; int i;
    vi.codec_setup = setup; vd.vi = &vi; vb.vd = &vd; vb.W = 1; info.rate = 44100; info.ampdB = 100;
    look.ln = 50; look.m = 2; look.linearmap = maps; look.vi = &info;
    for (i = 0; i < 200; ++i) g_block[i] = 777;
    g_curve = out; g_map = g_block; g_lsp = lsp;
    bool ok = floor0_inverse2(&vb, &look, lsp, out) == 1 && g_calls == 1 && g_args && g_malloc == 1 && g_size == 129 * 4;
    ok &= maps[1] == g_block && maps[0] == 0 && look.n[1] == 128 && look.n[0] == 0 && g_block[0] == 0 && g_block[128] == -1 && g_block[129] == 777;
    for (i = 0; i < 128; ++i) {
        int want = (int)floor(Bark(22050.0 / 128 * i) * 50 / Bark(22050.0));
        ok &= g_block[i] >= want - 1 && g_block[i] <= want + 1 && g_block[i] < 50 && (i == 0 || g_block[i] >= g_block[i - 1]);
    }
    for (i = 0; i < 130; ++i) out[i] = 3.0f;
    ok &= floor0_inverse2(&vb, &look, 0, out) == 0 && g_calls == 1 && g_malloc == 1;     // no amplitude: a silent curve, the map is kept
    for (i = 0; i < 130; ++i) ok &= out[i] == (i < 128 ? 0.0f : 3.0f);
    std::printf(ok ? "00ca39c0_TEST PASS\n" : "00ca39c0_TEST FAIL\n");
    return ok ? 0 : 1;
}
