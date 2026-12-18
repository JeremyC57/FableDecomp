// Behaviour test for 0x006436C0 vector<CMinimapData::MinimapTheme>::_M_fill_insert: both in-place arms of STLport 4.6's
// fill-insert over the 4-byte theme enum (tail longer than n: slide and fill; tail shorter: fill past the end, then move the tail),
// n == 0 as a no-op, and the overflow arm handing off when the spare capacity is short.
#include <cstdio>
#include <new>
enum MinimapTheme { MinimapTheme_None, MinimapTheme_Grass, MinimapTheme_Earth, MinimapTheme_Wood, MinimapTheme_Snow };
static int overflowCalls; static unsigned int overflowLen;
struct Vec {
    MinimapTheme* start; MinimapTheme* finish; MinimapTheme* eos;
    void InsertOverflow(MinimapTheme*, const MinimapTheme&, unsigned int n) { ++overflowCalls; overflowLen = n; }
    void FillInsert(MinimapTheme* pos, unsigned int n, const MinimapTheme& x)
    {
        if (n == 0) return;
        if ((unsigned int)(eos - finish) >= n) {
            MinimapTheme xc = x;
            unsigned int after = (unsigned int)(finish - pos); MinimapTheme* old_finish = finish;
            if (after > n) {
                MinimapTheme* d = finish; for (MinimapTheme* s = finish - n; s != finish; ++s, ++d) new (d) MinimapTheme(*s);
                finish += n;
                MinimapTheme* r = old_finish; for (MinimapTheme* l = old_finish - n; l != pos; ) *--r = *--l;
                for (MinimapTheme* p = pos; p != pos + n; ++p) *p = xc;
            } else {
                MinimapTheme* c = finish; for (unsigned int k = n - after; k > 0; --k, ++c) new (c) MinimapTheme(xc);
                finish += n - after;
                MinimapTheme* d = finish; for (MinimapTheme* s = pos; s != old_finish; ++s, ++d) new (d) MinimapTheme(*s);
                finish += after;
                for (MinimapTheme* p = pos; p != old_finish; ++p) *p = xc;
            }
        } else
            InsertOverflow(pos, x, n);
    }
};
int main()
{
    MinimapTheme buf[10] = { MinimapTheme_Grass, MinimapTheme_Earth, MinimapTheme_Wood, MinimapTheme_Snow };
    Vec v = { buf, buf + 4, buf + 10 };
    v.FillInsert(buf + 1, 2, MinimapTheme_None);
    int ok = v.finish == buf + 6 && buf[0] == MinimapTheme_Grass && buf[1] == MinimapTheme_None && buf[2] == MinimapTheme_None &&
             buf[3] == MinimapTheme_Earth && buf[4] == MinimapTheme_Wood && buf[5] == MinimapTheme_Snow;
    v.FillInsert(buf + 5, 3, MinimapTheme_Wood);
    ok = ok && v.finish == buf + 9 && buf[5] == MinimapTheme_Wood && buf[7] == MinimapTheme_Wood && buf[8] == MinimapTheme_Snow;
    v.FillInsert(buf, 0, MinimapTheme_Grass);
    ok = ok && v.finish == buf + 9 && overflowCalls == 0;
    v.FillInsert(buf + 2, 4, MinimapTheme_Grass);
    ok = ok && overflowCalls == 1 && overflowLen == 4 && v.finish == buf + 9;
    if (!ok) { std::printf("006436c0_TEST FAIL\n"); return 1; }
    std::printf("006436c0_TEST PASS\n");
    return 0;
}
