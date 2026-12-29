// Behaviour test for 0x00CA20A0 accumulate_fit(flr, mdct, x0, x1, a, n, info) of floor1.c, reached through a caller that runs over the segments, linked with the row object.
#include <cstdio>
struct vorbis_info_floor1 { int partitions, partitionclass[31], class_dim[16], class_subs[16], class_book[16], class_subbook[16][8], mult, postlist[65];
    float maxover, maxunder, maxerr, twofitweight, twofitatten; int n; };
struct lsfit_acc { long x0, x1, xa, ya, x2a, y2a, xya, an; };
static int Level(float db) { int i = (int)(db * 7.3142857f + 1023.5f); return i > 1023 ? 1023 : i < 0 ? 0 : i; }   // vorbis_dBquant
extern "C" int __cdecl vorbis_floor1_accumulate_caller(const float* logmdct, const float* logmask, lsfit_acc* fits, int posts, int n, vorbis_info_floor1* info);

// The sums of the lines first..last: near lines (the mdct reaches the floor) weigh once more.
static bool Holds(const lsfit_acc& a, const float* mask, const float* mdct, int first, int last, long x0, long x1, int* near_)
{
    long s[2][6] = { { 0 } }; int i, k, na = 0;
    for (i = first; i <= last; ++i) { long q = Level(mask[i]); if (!q) continue; int g = mdct[i] + 6.0f >= mask[i] ? 0 : 1; if (!g) ++na; long v[6] = { i, q, i * i, q * q, i * q, 1 }; for (k = 0; k < 6; ++k) s[g][k] += v[k]; }
    int w = (int)((s[0][5] + s[1][5]) * 3.0f / (na + 1)); long t[6]; for (k = 0; k < 6; ++k) t[k] = s[0][k] * w + s[0][k] + s[1][k];
    *near_ += na;
    return a.x0 == x0 && a.x1 == x1 && a.xa == t[0] && a.ya == t[1] && a.x2a == t[2] && a.y2a == t[3] && a.xya == t[4] && a.an == t[5];
}

int main()
{
    static vorbis_info_floor1 info; info.postlist[1] = 4; info.postlist[2] = 8; info.twofitweight = 3.0f; info.twofitatten = 6.0f; int i, na = 0;
    static const float mask[9] = { -100.0f, -90.0f, -80.0f, -200.0f, -70.0f, -60.0f, -50.0f, -40.0f, -30.0f };          // the fourth line is below the scale
    static const float mdct[9] = { -106.0f, -97.0f, -80.0f, -80.0f, -90.0f, -10.0f, -57.0f, -40.0f, -30.0f };          // near: 0, 2, 5
    lsfit_acc fits[2]; for (i = 0; i < 16; ++i) ((long*)fits)[i] = 77;
    int got = vorbis_floor1_accumulate_caller(mdct, mask, fits, 3, 7, &info);
    bool ok = Holds(fits[0], mask, mdct, 0, 4, 0, 4, &na) && Holds(fits[1], mask, mdct, 4, 6, 4, 8, &na);                // cut at n, the end post stays
    ok &= got == na && na == 3 && fits[0].an == 2 * 4 + 4;
    std::printf(ok ? "00ca20a0_TEST PASS\n" : "00ca20a0_TEST FAIL\n");
    return ok ? 0 : 1;
}
