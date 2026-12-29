// Behaviour test for 0x00CA2010 render_line0(x0, x1, y0, y1, d) of floor1.c: the integer line, end point left out, linked with the row object.
#include <cstdio>
extern "C" void __cdecl render_line0_caller(int x0, int x1, int y0, int y1, int* d);

static bool Line(int x0, int x1, int y0, int y1)
{
    int d[40], i; for (i = 0; i < 40; ++i) d[i] = -99;
    render_line0_caller(x0, x1, y0, y1, d);
    int up = y1 >= y0, dy = up ? y1 - y0 : y0 - y1; bool ok = true;
    for (i = 0; i < 40; ++i) {
        int off = i >= x0 && i < x1 ? dy * (i - x0) / (x1 - x0) : 0;
        ok &= d[i] == (i < x0 || i >= x1 ? -99 : up ? y0 + off : y0 - off);
    }
    return ok;
}

int main()
{
    bool ok = Line(0, 10, 0, 20) && Line(3, 17, 5, 9) && Line(3, 17, 9, 5) && Line(2, 39, 0, 100) && Line(2, 39, 100, 0) && Line(5, 6, 1, 8) && Line(0, 7, 4, 4);
    std::printf(ok ? "00ca2010_TEST PASS\n" : "00ca2010_TEST FAIL\n");
    return ok ? 0 : 1;
}
