// Behaviour test for 0x0087AFF0 NMaths::GetRootsNumerically<CCotMethod>.
// The row is a template instance over a class of an unnamed namespace: its symbol carries a hash of the row's file path (`?A0x........`), so no other file can
// name it, and a plain link drops it, because nothing refers to it. The test therefore takes GFSin from the row's object (it does not link without it), checks
// its values, and has two modes, told apart at run time and printed:
//   REAL OBJECT (linked with /OPT:NOREF): the function is found in the test's own image as the code that refers to DELTA_NOTIONAL_ZERO (only the row's
//     object does; its first reference is in the first 16 bytes) and called through a pointer (/Gr: result vector in ecx, the functor in edx, the two floats and
//     two longs on the stack). Every case is compared float for float with the reference model.
//   MODEL ONLY (a plain link, as the landing verifier does): the reference model alone is checked against the mathematics (each root brackets a sign change
//     within the accuracy). This mode does not run the row's function.
// Fixtures: the functor is four floats Tx, Ty, Rad, Ki; its value is (Tx/Rad - sin a) / (Ty/Rad - cos a) + 1/tan(a + Ki) with the angles
//   in turns (the constant 0x0124F2B8), so it has poles as well as roots. The result is an STLport vector<float> (start, finish, end of storage; malloc / free).
//   DELTA_NOTIONAL_ZERO 0x0129BA3C = 0.0001f.
// Reference model: as in the test of 0x008185B0 (another instance of the same template). A pole changes the sign too, so it counts as a bracket; there the values
//   grow and the flags drop it. A case is compared only when no decision of the model is within rounding distance of flipping; the others are counted as skipped.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
extern "C" {
__declspec(dllimport) void* __stdcall GetModuleHandleA(const char* name);
__declspec(dllimport) void* __stdcall CreateThread(void* attributes, unsigned long stack, unsigned long (__stdcall* start)(void*), void* param, unsigned long flags, unsigned long* id);
__declspec(dllimport) void __stdcall Sleep(unsigned long ms);
__declspec(dllimport) void __stdcall ExitProcess(unsigned int code);
__declspec(dllimport) void* __stdcall SetUnhandledExceptionFilter(long (__stdcall* filter)(void*));
}

extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
static const float* g_delta_ptr = &DELTA_NOTIONAL_ZERO;                 // read from data: the test's code never names the constant
static const double kDelta = (double)0.0001f;
double __fastcall GFSin(float angle);                                       // from the row's object
static const double TWO_PI = 6.283185482025146484375;                      // the float 6.2831855f as a double: the value at 0x0124F2B8

struct Functor { float Tx, Ty, Rad, Ki; };
struct VecF { float* start; float* finish; float* eos; };
typedef VecF* (__fastcall *RowFn)(VecF* result, const Functor* func, float range_start, float range_end, long num_roots, long num_asymptotes);

static int g_fail, g_cases, g_compared, g_skipped;
static void Fail(const char* what, double got, double want)
{
    if (g_fail++ < 20) printf("FAIL case %d: %s got %.9g want %.9g\n", g_cases, what, got, want);
}
static unsigned long g_seed = 90210;
static unsigned long Rnd() { g_seed = g_seed * 1664525u + 1013904223u; return g_seed >> 8; }
static float RndF(long range, float div) { return (float)((long)(Rnd() % (unsigned long)(2 * range + 1)) - range) / div; }

static double Value(const Functor& f, double x)
{
    double a = x * TWO_PI, b = (x + (double)f.Ki) * TWO_PI;
    return ((double)f.Tx / f.Rad - sin(a)) / ((double)f.Ty / f.Rad - cos(a)) + 1.0 / tan(b);
}

enum { MAXR = 64 };
struct Model { int n; float root[MAXR]; bool robust; long steps; };
static const double kMargin = 2e-6;
static void Near(Model& m, double v, double size) { if (fabs(v) < kMargin * (1 + fabs(size))) m.robust = false; }

static void RunModel(const Functor& f, float range_start, float range_end, long num_roots, long num_asymptotes, Model& m)
{
    m.n = 0; m.robust = true;
    float mod_start = (float)((double)range_start - kDelta);
    float width = (float)((kDelta + (double)range_end) - (double)mod_start);
    static float bs[4096], be[4096];
    long steps = num_roots + num_asymptotes - 1, found; int nb;
    do
    {
        ++steps; nb = 0; found = 0;
        float step = (float)((double)width / (double)steps);
        float a = mod_start; float b = (float)((double)step + (double)a);
        double va = Value(f, a); Near(m, va, va);
        for (long c = 0; c != steps; ++c)
        {
            double vb = Value(f, b); Near(m, vb, vb);
            if ((va >= 0.0 && vb <= 0.0) || (va <= 0.0 && vb >= 0.0)) { ++found; if (nb < 4096) { bs[nb] = a; be[nb] = b; ++nb; } }
            va = vb; a = b; b = (float)((double)b + (double)step);
        }
        if (steps > 400) { m.robust = false; m.n = -1; return; }           // not asked of the row: the caller keeps the count reachable
    } while (found < num_roots + num_asymptotes);
    m.steps = steps;
    float kept[MAXR * 4]; int nk = 0;
    for (int k = 0; k < nb; ++k)
    {
        float a = bs[k], b = be[k];
        double va = Value(f, a), vb = Value(f, b);
        bool fa = true, fb = true; double sa = va, sb = vb;
        while ((double)b - (double)a > (double)0.001f)
        {
            double mid = ((double)a + (double)b) * 0.5;
            vb = Value(f, mid); Near(m, vb, vb);
            bool same = va <= 0.0 ? vb <= 0.0 : vb >= 0.0;
            if (same)
            {
                va = vb; a = (float)mid;
                double d = fabs(va) - (fabs(sa) + kDelta); Near(m, d, va);
                fa = !(d > 0.0); sa = va;
            }
            else
            {
                b = (float)mid;
                double d = fabs(vb) - (fabs(sb) + kDelta); Near(m, d, vb);
                fb = !(d > 0.0); sb = vb;
            }
        }
        if (fa && fb && nk < MAXR * 4) kept[nk++] = a;
    }
    for (int k = 0; k < nk; ++k)
    {
        float r = kept[k];
        if (fabs((double)r - (double)range_start) < 1e-7 || fabs((double)r - (double)range_end) < 1e-7) m.robust = false;
        if (r >= range_start && r < range_end) { if (m.n < MAXR) m.root[m.n++] = r; else m.robust = false; }
    }
}

// the number of sign changes of the function over the widened range (fine sampling), so that a case never asks for more
static int SignChanges(const Functor& f, float range_start, float range_end)
{
    double lo = (double)range_start - kDelta, hi = (double)range_end + kDelta; int n = 0;
    double prev = Value(f, lo);
    for (int i = 1; i <= 6000; ++i)
    {
        double v = Value(f, lo + (hi - lo) * i / 6000.0);
        if ((prev < 0.0) != (v < 0.0)) ++n;
        prev = v;
    }
    return n;
}

static RowFn g_row;
static void Run(const Functor& f, float range_start, float range_end, long num_roots, long num_asymptotes)
{
    ++g_cases;
    static Model m; RunModel(f, range_start, range_end, num_roots, num_asymptotes, m);
    // the model against the mathematics: every kept root starts a bracket no wider than the accuracy that holds a sign change
    if (m.robust)
        for (int k = 0; k < m.n; ++k)
        {
            double a = m.root[k], va = Value(f, a); bool changes = false;                  // sampled, for a root and a pole may lie in one bracket
            for (int i = 1; i <= 101 && !changes; ++i) { double vb = Value(f, a + 0.00001 * i); changes = (va <= 0.0 && vb >= 0.0) || (va >= 0.0 && vb <= 0.0); }
            if (!changes) Fail("model root does not bracket a sign change", a, 0);
            if (k > 0 && !(m.root[k] > m.root[k - 1])) Fail("model roots not ascending", m.root[k], m.root[k - 1]);
        }
    if (!g_row) return;
    if (!m.robust || m.n < 0) { ++g_skipped; return; }
    ++g_compared;
    Functor copy = f; VecF v; v.start = (float*)0x11111111; v.finish = (float*)0x22222222; v.eos = (float*)0x33333333;
    VecF* r = g_row(&v, &copy, range_start, range_end, num_roots, num_asymptotes);
    if (r != &v) Fail("returned pointer", (double)(unsigned long)r, (double)(unsigned long)&v);
    if (memcmp(&copy, &f, sizeof f)) Fail("functor written", 1, 0);
    int n = (int)(v.finish - v.start);
    if (n != m.n) Fail("root count", n, m.n);
    else
        for (int k = 0; k < n; ++k)
            if (memcmp(&v.start[k], &m.root[k], 4)) Fail("root value", v.start[k], m.root[k]);
    if (n > 0 && v.eos < v.finish) Fail("end of storage before finish", 0, 1);
    if (v.start) free(v.start);
}

static RowFn FindRow()
{
    unsigned char* base = (unsigned char*)GetModuleHandleA(0);
    unsigned long lfanew; memcpy(&lfanew, base + 0x3C, 4);
    unsigned char* nt = base + lfanew;
    unsigned short nsec, optsize; memcpy(&nsec, nt + 6, 2); memcpy(&optsize, nt + 0x14, 2);
    unsigned char* sec = nt + 0x18 + optsize;                              // section headers, 40 bytes each
    unsigned long want = (unsigned long)g_delta_ptr; unsigned char* first = 0; unsigned char* last = 0; int refs = 0;
    for (int i = 0; i < nsec; ++i, sec += 40)
    {
        unsigned long vsize, va, flags; memcpy(&vsize, sec + 8, 4); memcpy(&va, sec + 0xC, 4); memcpy(&flags, sec + 0x24, 4);
        if (!(flags & 0x20000000)) continue;                               // executable sections only
        unsigned char* p = base + va;
        for (unsigned long k = 0; k + 4 <= vsize; ++k)
        {
            unsigned long v; memcpy(&v, p + k, 4);
            if (v == want) { if (!first) first = p + k; last = p + k; ++refs; }
        }
    }
    if (!first) return 0;
    unsigned char* start = (unsigned char*)((unsigned long)first & ~15ul);
    if (refs < 2 || last - start > 0x800) { printf("unexpected references to DELTA_NOTIONAL_ZERO (%d, span %ld)\n", refs, (long)(last - start)); ++g_fail; return 0; }
    return (RowFn)start;
}

static unsigned long __stdcall Watchdog(void*) { Sleep(25000); printf("0087aff0_TEST FAIL (timeout)\n"); fflush(stdout); ExitProcess(3); return 0; }
static long __stdcall Crash(void*) { printf("0087aff0_TEST FAIL (exception)\n"); fflush(stdout); ExitProcess(4); return 0; }

static Functor Make(float tx, float ty, float rad, float ki) { Functor f; f.Tx = tx; f.Ty = ty; f.Rad = rad; f.Ki = ki; return f; }

static void Anchors()
{
    // positions inside and outside the circle of the radius, one turn and parts of it, with and without an offset of the second angle
    static const float at[6][4] = { { 3, 4, 1, 0 }, { 3, 4, 1, 0.25f }, { -2, 1, 1.5f, 0.1f }, { 0.3f, 0.2f, 1, 0 }, { 0, 5, 2, 0.5f }, { 10, -1, 0.5f, -0.3f } };
    for (int i = 0; i < 6; ++i) {
        Functor f = Make(at[i][0], at[i][1], at[i][2], at[i][3]);
        Run(f, 0.0f, 1.0f, 1, 0); Run(f, 0.0f, 1.0f, 2, 0); Run(f, 0.0f, 1.0f, 0, 2); Run(f, 0.0f, 1.0f, 1, 1); Run(f, 0.0f, 1.0f, 2, 2); Run(f, 0.1f, 1.9f, 2, 2);
    }
    // a root and a pole 0.00002 to 0.00005 apart, in a range of no width: the last bracket starts behind the end of the range, so its root is dropped
    Run(Make(10000, 2, 1, 0), 0.499943f, 0.499943f, 1, 1);
}

static void RandomCases(int n)
{
    for (int c = 0; c < n; ++c)
    {
        Functor f = Make(RndF(4000, 1000.0f), RndF(4000, 1000.0f), 0.2f + (float)(Rnd() % 3000) / 1000.0f, (Rnd() % 4) ? RndF(1000, 1000.0f) : 0.0f);
        float rs = RndF(2000, 1000.0f); float re = rs + (float)(1 + Rnd() % 2500) / 1000.0f;
        int k = SignChanges(f, rs, re);
        if (k < 1) { --c; continue; }
        long want = 1 + (long)(Rnd() % (unsigned long)k);
        if (Rnd() % 4 == 0) want = k;
        long na = (Rnd() % 3 == 0) ? (long)(Rnd() % (unsigned long)(want + 1)) : 0;
        static Model pre; RunModel(f, rs, re, want - na, na, pre);
        if (pre.n < 0) { --c; continue; }                                 // needs more than 400 steps (two roots very close): not used
        Run(f, rs, re, want - na, na);
    }
}

int main()
{
    SetUnhandledExceptionFilter(Crash);
    CreateThread(0, 0, Watchdog, 0, 0, 0);
    if (fabs(GFSin(0.25f) - sin(0.25 * TWO_PI)) > 1e-15 || fabs(GFSin(0.1f) - sin((double)0.1f * TWO_PI)) > 1e-15) Fail("GFSin", GFSin(0.1f), sin((double)0.1f * TWO_PI));
    g_row = FindRow();
    Anchors();
    RandomCases(4000);
    if (g_row && g_compared < 2500) Fail("too few comparable cases", g_compared, 2500);
    if (g_fail) { printf("0087aff0_TEST FAIL (%d failures in %d cases)\n", g_fail, g_cases); return 1; }
    if (g_row) printf("0087aff0_TEST PASS (REAL OBJECT: %d cases, %d compared float for float, %d skipped as knife-edge)\n", g_cases, g_compared, g_skipped);
    else printf("0087aff0_TEST PASS (MODEL ONLY, %d cases: the row's anonymous-namespace instance is not in this link; a real-object run needs /OPT:NOREF)\n", g_cases);
    return 0;
}