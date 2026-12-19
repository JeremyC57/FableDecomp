// Behaviour test for libvorbis floor1_inverse1 (0x00CA3150): model of the 1.0.1 body with the bit reader and books stubbed by
// queues. Checks: a 0 "nonzero" bit gives NULL; the two endpoints are read with ilog(quant_q-1) bits; a partition with
// subclass bits decodes its cascade value through the class book and picks each dimension's subbook from its low bits (a
// negative subbook gives 0); an end of packet (-1) from either book gives NULL; posts are unwrapped against render_point of
// their neighbours (zero -> predicted|0x8000, odd / even small values -> -/+ half, large values beyond the room), and the
// neighbours of a used post lose their 0x8000 flag.
#include <cstdio>
#include <cstdlib>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; std::printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
static long q_bits[16]; static int q_nbits[16]; static int nb, rb;
static long q_book[16]; static int q_bookid[16]; static int nk, rk;
static long read_bits(int n) { q_nbits[rb] = n; return q_bits[rb++]; }
static long book_decode(int book) { q_bookid[rk] = book; return q_book[rk++]; }
static int ilog(unsigned int v) { int r = 0; while (v) { r++; v >>= 1; } return r; }
static int render_point(int x0, int x1, int y0, int y1, int x)
{
    y0 &= 0x7fff; y1 &= 0x7fff;
    int dy = y1 - y0, adx = x1 - x0, ady = std::abs(dy), err = ady * (x - x0), off = err / adx;
    return dy < 0 ? y0 - off : y0 + off;
}
struct Info { int partitions; int partitionclass[31]; int class_dim[16]; int class_subs[16]; int class_book[16]; int class_subbook[16][8]; int postlist[65]; };
struct Look { int hineighbor[63]; int loneighbor[63]; int posts; int quant_q; Info* vi; };
static int g_store[65];
static int* floor1_inverse1(Look* look)
{
    Info* info = look->vi;
    int i, j, k;
    if (read_bits(1) == 1) {
        int* fit_value = g_store;
        fit_value[0] = read_bits(ilog(look->quant_q - 1));
        fit_value[1] = read_bits(ilog(look->quant_q - 1));
        for (i = 0, j = 2; i < info->partitions; i++) {
            int klass = info->partitionclass[i];
            int cdim = info->class_dim[klass];
            int csubbits = info->class_subs[klass];
            int csub = 1 << csubbits;
            int cval = 0;
            if (csubbits) {
                cval = book_decode(info->class_book[klass]);
                if (cval == -1) goto eop;
            }
            for (k = 0; k < cdim; k++) {
                int book = info->class_subbook[klass][cval & (csub - 1)];
                cval >>= csubbits;
                if (book >= 0) {
                    if ((fit_value[j + k] = book_decode(book)) == -1) goto eop;
                } else fit_value[j + k] = 0;
            }
            j += cdim;
        }
        for (i = 2; i < look->posts; i++) {
            int predicted = render_point(info->postlist[look->loneighbor[i - 2]], info->postlist[look->hineighbor[i - 2]],
                                         fit_value[look->loneighbor[i - 2]], fit_value[look->hineighbor[i - 2]], info->postlist[i]);
            int hiroom = look->quant_q - predicted, loroom = predicted;
            int room = (hiroom < loroom ? hiroom : loroom) << 1;
            int val = fit_value[i];
            if (val) {
                if (val >= room) { if (hiroom > loroom) val = val - loroom; else val = -1 - (val - hiroom); }
                else { if (val & 1) val = -((val + 1) >> 1); else val >>= 1; }
                fit_value[i] = val + predicted;
                fit_value[look->loneighbor[i - 2]] &= 0x7fff;
                fit_value[look->hineighbor[i - 2]] &= 0x7fff;
            } else fit_value[i] = predicted | 0x8000;
        }
        return fit_value;
    }
eop:
    return 0;
}
static void Q(int n, const long* b, int m, const long* k)
{ nb = n; rb = 0; nk = m; rk = 0; for (int i = 0; i < n; i++) q_bits[i] = b[i]; for (int i = 0; i < m; i++) q_book[i] = k[i]; }
int main()
{
    static Info info; static Look look;
    // posts: x = 0, 100, 50, 25, 75 ; neighbours of post 2 = (0,1), post 3 = (0,2), post 4 = (2,1)
    info.postlist[0] = 0; info.postlist[1] = 100; info.postlist[2] = 50; info.postlist[3] = 25; info.postlist[4] = 75;
    info.partitions = 1; info.partitionclass[0] = 2; info.class_dim[2] = 3; info.class_subs[2] = 1; info.class_book[2] = 9;
    info.class_subbook[2][0] = 4; info.class_subbook[2][1] = -1;
    look.posts = 5; look.quant_q = 256; look.vi = &info;
    look.loneighbor[0] = 0; look.hineighbor[0] = 1; look.loneighbor[1] = 0; look.hineighbor[1] = 2; look.loneighbor[2] = 2; look.hineighbor[2] = 1;
    { long b[] = { 0 }; Q(1, b, 0, 0); CHECK(floor1_inverse1(&look) == 0 && rb == 1); }
    // cascade 0b010: dims use subbook bit 0 -> 4, bit 1 -> -1 (zero), bit 0 -> 4
    { long b[] = { 1, 100, 200 }; long k[] = { 2, 0, 7 }; Q(3, b, 3, k);
      int* f = floor1_inverse1(&look);
      CHECK(f != 0 && q_nbits[1] == 8 && q_nbits[2] == 8 && q_bookid[0] == 9 && q_bookid[1] == 4 && q_bookid[2] == 4);
      // post 2: predicted 150, val 0 -> 150|0x8000 (unflagged again below by post 4); post 3: predicted (100..150 at 25) = 125, flagged
      CHECK(f[3] == (125 | 0x8000));
      // post 4: lo = post 2 (150 masked), hi = post 1: predicted 175, room = min(81,175)*2 = 162, 7 odd -> -4 -> 171; neighbours unflagged
      CHECK(f[4] == 171 && f[2] == 150 && f[1] == 200); }
    { long b[] = { 1, 100, 200 }; long k[] = { -1 }; Q(3, b, 1, k); CHECK(floor1_inverse1(&look) == 0); }
    { long b[] = { 1, 100, 200 }; long k[] = { 0, -1 }; Q(3, b, 2, k); CHECK(floor1_inverse1(&look) == 0); }
    // large value beyond the room, hiroom < loroom: val = -1 - (val - hiroom)
    { long b[] = { 1, 100, 200 }; long k[] = { 0, 0, 0, 170 }; info.class_subbook[2][0] = 4; Q(3, b, 4, k);
      int* f = floor1_inverse1(&look);
      CHECK(f != 0 && f[4] == 85 && f[2] == 150 && f[3] == (125 | 0x8000)); }   // 175 + (-1 - (170 - 81))
    if (g_fail == 0) std::printf("00ca3150_TEST PASS\n");
    return g_fail;
}
