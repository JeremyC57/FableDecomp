// Behaviour test for 0x006435A0 vector<CMinimapData::MinimapTheme>::_M_insert_overflow (__false_type): the new capacity is
// size + max(size, fill_len); the prefix is copied, fill_len copies of x follow (fill_len == 1 constructs one), the suffix is copied
// unless atend, the old block is freed and the three pointers are reset.
#include <cstdio>
#include <cstdlib>
#include <new>
enum MinimapTheme { MinimapTheme_None, MinimapTheme_Grass, MinimapTheme_Earth, MinimapTheme_Wood, MinimapTheme_Snow };
struct Vec {
    MinimapTheme* start; MinimapTheme* finish; MinimapTheme* eos;
    void InsertOverflow(MinimapTheme* pos, const MinimapTheme& x, unsigned int fill, bool atend)
    {
        unsigned int old = (unsigned int)(finish - start);
        unsigned int len = old + (old > fill ? old : fill);
        MinimapTheme* ns = len ? (MinimapTheme*)std::malloc(len * sizeof(MinimapTheme)) : 0;
        MinimapTheme* nf = ns;
        for (MinimapTheme* s = start; s != pos; ++s, ++nf) new (nf) MinimapTheme(*s);
        if (fill == 1) { new (nf) MinimapTheme(x); ++nf; }
        else for (unsigned int k = fill; k > 0; --k, ++nf) new (nf) MinimapTheme(x);
        if (!atend) for (MinimapTheme* s = pos; s != finish; ++s, ++nf) new (nf) MinimapTheme(*s);
        if (start) std::free(start);
        start = ns; finish = nf; eos = ns + len;
    }
};
int main()
{
    Vec v; v.start = (MinimapTheme*)std::malloc(3 * sizeof(MinimapTheme)); v.finish = v.start + 3; v.eos = v.finish;
    v.start[0] = MinimapTheme_Grass; v.start[1] = MinimapTheme_Earth; v.start[2] = MinimapTheme_Wood;
    v.InsertOverflow(v.start + 1, MinimapTheme_Snow, 2, false);
    int ok = v.eos - v.start == 6 && v.finish - v.start == 5 && v.start[0] == MinimapTheme_Grass && v.start[1] == MinimapTheme_Snow &&
             v.start[2] == MinimapTheme_Snow && v.start[3] == MinimapTheme_Earth && v.start[4] == MinimapTheme_Wood;
    v.InsertOverflow(v.finish, MinimapTheme_None, 1, true);
    ok = ok && v.eos - v.start == 10 && v.finish - v.start == 6 && v.start[5] == MinimapTheme_None;
    Vec e = { 0, 0, 0 };
    e.InsertOverflow(0, MinimapTheme_Wood, 4, false);
    ok = ok && e.eos - e.start == 4 && e.finish - e.start == 4 && e.start[3] == MinimapTheme_Wood;
    std::free(v.start); std::free(e.start);
    if (!ok) { std::printf("006435a0_TEST FAIL\n"); return 1; }
    std::printf("006435a0_TEST PASS\n");
    return 0;
}
