// Behaviour test for 0x00CA1E00 render_point(x0, x1, y0, y1, x) of floor1.c: the height of the line at x, flag bits of the ends masked off, linked with the row object.
#include <cstdio>
extern "C" int __cdecl render_point_caller(int x0, int x1, int y0, int y1, int x);

int main()
{
    bool ok = render_point_caller(0, 10, 0, 20, 5) == 10 && render_point_caller(0, 10, 20, 0, 3) == 14 && render_point_caller(10, 13, 5, 7, 11) == 5
        && render_point_caller(10, 13, 7, 5, 12) == 6 && render_point_caller(0, 10, 0x8000, 0x8014, 5) == 10 && render_point_caller(4, 9, 3, 3, 8) == 3;
    std::printf(ok ? "00ca1e00_TEST PASS\n" : "00ca1e00_TEST FAIL\n");
    return ok ? 0 : 1;
}
