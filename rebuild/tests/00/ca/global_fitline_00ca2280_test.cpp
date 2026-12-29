// Behaviour test for 0x00CA2280 fit_line(a, fits, y0, y1) of floor1.c, reached through a caller, linked with the row object.
#include <cstdio>
struct lsfit_acc { long x0, x1, xa, ya, x2a, y2a, xya, an; };
static double __cdecl Floor(double x) { double i = (double)(long)x; return i > x ? i - 1.0 : i; }
extern "C" double (__cdecl* _imp__floor)(double) = Floor;                     // the import the row calls through
extern "C" void __cdecl fit_line_caller(lsfit_acc* a, int fits, int* y0, int* y1);
static void Clear(lsfit_acc* a, long x0, long x1) { lsfit_acc z = { x0, x1, 0, 0, 0, 0, 0, 0 }; *a = z; }
static void Point(lsfit_acc* a, long x, long y) { a->xa += x; a->ya += y; a->x2a += x * x; a->y2a += y * y; a->xya += x * y; ++a->an; }
static bool Fit(lsfit_acc* a, int fits, int y0, int y1, int want0, int want1) { fit_line_caller(a, fits, &y0, &y1); return y0 == want0 && y1 == want1; }

int main()
{
    lsfit_acc a[2]; long x; Clear(a, 0, 10); Clear(a + 1, 10, 20);
    bool ok = Fit(a, 2, -1, -1, 0, 0);                                        // no points at all
    ok &= Fit(a, 2, 100, 200, 100, 200);                                      // the two ends alone
    for (x = 0; x <= 10; ++x) Point(a, x, 2 * x + 10); for (x = 10; x <= 20; ++x) Point(a + 1, x, 2 * x + 10);
    ok &= Fit(a, 2, -1, -1, 10, 50) && Fit(a, 1, -1, -1, 10, 30);
    Clear(a, 0, 20); Point(a, 10, 20); ok &= Fit(a, 1, 5, -1, 5, 35);         // a given first end counts as a point
    Clear(a, 5, 25); Point(a, 15, 30); ok &= Fit(a, 1, 10, -1, 10, 50);
    Clear(a, 0, 20); Point(a, 0, 20); ok &= Fit(a, 1, -1, 60, 20, 60);        // and so does the last
    Clear(a, 0, 100); for (x = 40; x <= 50; ++x) Point(a, x, 20 * x - 100); ok &= Fit(a, 1, -1, -1, 0, 1023);     // held in the scale
    Clear(a, 0, 100); for (x = 40; x <= 50; ++x) Point(a, x, 1900 - 20 * x); ok &= Fit(a, 1, -1, -1, 1023, 0);
    std::printf(ok ? "00ca2280_TEST PASS\n" : "00ca2280_TEST FAIL\n");
    return ok ? 0 : 1;
}
