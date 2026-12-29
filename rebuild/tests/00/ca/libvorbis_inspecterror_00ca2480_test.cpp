// Behaviour test for 0x00CA2480 inspect_error(x0, x1, y0, y1, mask, mdct, info) of floor1.c, reached through a caller, linked with the row object.
#include <cstdio>
struct vorbis_info_floor1 { int partitions, partitionclass[31], class_dim[16], class_subs[16], class_book[16], class_subbook[16][8], mult, postlist[65];
    float maxover, maxunder, maxerr, twofitweight, twofitatten; int n; };
struct lsfit_acc { long x0, x1, xa, ya, x2a, y2a, xya, an; };
static int Level(float db) { int i = (int)(db * 7.3142857f + 1023.5f); return i > 1023 ? 1023 : i < 0 ? 0 : i; }   // vorbis_dBquant
extern "C" int __cdecl vorbis_floor1_inspect_caller(const float* logmdct, const float* logmask, int lx, int hx, int ly, int hy, vorbis_info_floor1* info);

int main()
{
    static vorbis_info_floor1 info; info.maxover = 20.0f; info.maxunder = 30.0f; info.maxerr = 100.0f; info.twofitatten = 6.0f;
    float mask[20], loud[20], quiet[20]; int i; for (i = 0; i < 20; ++i) { mask[i] = loud[i] = -100.0f; quiet[i] = -120.0f; }
    int y = Level(-100.0f);
    bool ok = vorbis_floor1_inspect_caller(loud, mask, 0, 16, y, y, &info) == 0;
    ok &= vorbis_floor1_inspect_caller(loud, mask, 0, 16, y + 11, y + 11, &info) == 1 && vorbis_floor1_inspect_caller(loud, mask, 0, 16, y + 9, y + 9, &info) == 0;     // the mean error
    ok &= vorbis_floor1_inspect_caller(loud, mask, 0, 3, y + 15, y + 15, &info) == 0;                                       // too few lines for a verdict
    info.maxerr = 5000.0f;
    ok &= vorbis_floor1_inspect_caller(loud, mask, 0, 16, y + 31, y + 31, &info) == 1 && vorbis_floor1_inspect_caller(loud, mask, 0, 16, y + 29, y + 29, &info) == 0;   // above the floor
    ok &= vorbis_floor1_inspect_caller(loud, mask, 0, 16, y - 21, y - 21, &info) == 1 && vorbis_floor1_inspect_caller(loud, mask, 0, 16, y - 19, y - 19, &info) == 0;   // below it
    ok &= vorbis_floor1_inspect_caller(quiet, mask, 0, 16, y + 40, y + 40, &info) == 0;                                     // where the mdct is far below, the mean alone counts
    info.maxerr = 0.0f; info.maxover = info.maxunder = 0.0f; ok &= vorbis_floor1_inspect_caller(quiet, mask, 0, 16, y + 4, y + 4, &info) == 1;
    info.maxerr = 3.0f; info.maxover = info.maxunder = 3.0f; for (i = 0; i < 20; ++i) mask[i] = loud[i] = -100.0f + i;       // a slope that is not whole
    ok &= vorbis_floor1_inspect_caller(loud, mask, 2, 18, Level(mask[2]), Level(mask[18]), &info) == 0 && vorbis_floor1_inspect_caller(loud, mask, 2, 18, Level(mask[18]), Level(mask[2]), &info) == 1;
    for (i = 0; i < 20; ++i) mask[i] = loud[i] = -100.0f - 1.3f * i;
    ok &= vorbis_floor1_inspect_caller(loud, mask, 2, 18, Level(mask[2]), Level(mask[18]), &info) == 0;                      // and one that falls
    for (i = 0; i < 20; ++i) mask[i] = loud[i] = -100.0f; mask[5] = loud[5] = -200.0f; info.maxerr = 1e6f;
    ok &= vorbis_floor1_inspect_caller(loud, mask, 0, 16, y, y, &info) == 0 && vorbis_floor1_inspect_caller(loud, mask, 5, 16, y, y, &info) == 1;   // a line below the scale is passed over, but not as the first
    std::printf(ok ? "00ca2480_TEST PASS\n" : "00ca2480_TEST FAIL\n");
    return ok ? 0 : 1;
}
