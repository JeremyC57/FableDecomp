// Behaviour test for 0x00CA26C0 floor1_fit(vb, look, logmdct, logmask) of floor1.c, linked with the row object.
#include <cstdio>
#include <cstring>
struct vorbis_block;
struct vorbis_info_floor1 { int partitions, partitionclass[31], class_dim[16], class_subs[16], class_book[16], class_subbook[16][8], mult, postlist[65];
    float maxover, maxunder, maxerr, twofitweight, twofitatten; int n; };
struct vorbis_look_floor1 { int sorted_index[65], forward_index[65], reverse_index[65], hineighbor[63], loneighbor[63], posts, n, quant_q; vorbis_info_floor1* vi;
    long phrasebits, postbits, frames; };
static int g_out[8]; static long g_bytes = 0; static vorbis_block* g_vb = 0; static int g_exit = 0;
extern "C" void* __fastcall _vorbis_block_alloc(vorbis_block* vb, long bytes) { g_vb = vb; g_bytes = bytes; return g_out; }   // stub
static double __cdecl Floor(double x) { double i = (double)(long)x; return i > x ? i - 1.0 : i; }
static void __cdecl Exit(int) { ++g_exit; }
extern "C" double (__cdecl* _imp__floor)(double) = Floor;    // the imports the row calls through
extern "C" void (__cdecl* _imp__exit)(int) = Exit;
extern "C" int* __fastcall floor1_fit(vorbis_block* vb, vorbis_look_floor1* look, const float* logmdct, const float* logmask);

static vorbis_info_floor1 s_info; static vorbis_look_floor1 s_look; static float s_mask[128];
static bool Near(int got, int want) { return got >= want - 2 && got <= want + 2; }
static int Level(float db) { return (int)(db * 7.3142857f + 1023.5f); }

int main()
{
    // three posts: 0, 128 and, between them, 64
    s_info.postlist[1] = 128; s_info.postlist[2] = 64; s_info.maxover = 20.0f; s_info.maxunder = 20.0f; s_info.maxerr = 100.0f; s_info.twofitweight = 1.0f;
    s_look.sorted_index[1] = 64; s_look.sorted_index[2] = 128; s_look.reverse_index[1] = 2; s_look.reverse_index[2] = 1;
    s_look.hineighbor[0] = 1; s_look.loneighbor[0] = 0; s_look.posts = 3; s_look.n = 128; s_look.vi = &s_info;
    int i, vb; vorbis_block* block = (vorbis_block*)&vb;
    for (i = 0; i < 128; ++i) s_mask[i] = -100.0f;                                          // flat: the middle post is only predicted
    bool ok = floor1_fit(block, &s_look, s_mask, s_mask) == g_out && g_vb == block && g_bytes == 12;
    ok &= g_out[0] == Level(-100.0f) && g_out[1] == Level(-100.0f) && g_out[2] == (Level(-100.0f) | 0x8000);
    for (i = 0; i < 128; ++i) s_mask[i] = i < 64 ? -100.0f + 0.625f * i : -60.0f - 0.625f * (i - 64);   // a peak: the line is split there
    ok &= floor1_fit(block, &s_look, s_mask, s_mask) == g_out;
    ok &= Near(g_out[0], Level(-100.0f)) && Near(g_out[1], Level(-100.0f)) && Near(g_out[2], Level(-60.0f));
    for (i = 0; i < 128; ++i) s_mask[i] = -200.0f;                                          // nothing above the floor of the scale
    g_bytes = 0;
    ok &= floor1_fit(block, &s_look, s_mask, s_mask) == 0 && g_bytes == 0 && g_exit == 0;
    std::printf(ok ? "00ca26c0_TEST PASS\n" : "00ca26c0_TEST FAIL\n");
    return ok ? 0 : 1;
}
