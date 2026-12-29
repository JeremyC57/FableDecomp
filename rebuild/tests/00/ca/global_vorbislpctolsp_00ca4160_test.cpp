// Behaviour test for 0x00CA4160 vorbis_lpc_to_lsp(lpc, lsp, m) of libvorbis lsp.c, linked with the row object.
#include <cstdio>
#include <cmath>
#include <cstdlib>
extern "C" int __fastcall vorbis_lpc_to_lsp(float* lpc, float* lsp, int m);    // the row
extern "C" { void* _imp__qsort = (void*)qsort; }                              // the row calls qsort through the import table
static int Close(double a, double b) { return fabs(a - b) < 1e-3; }

// Builds the filter from chosen angles: A = (P + Q) / 2, P and Q being the products of 1 - 2 cos(w) z + z^2 times (1 + z) and (1 - z).
static bool Turn(const double* w, int m)
{
    double p[20] = { 1.0, 1.0 }, q[20] = { 1.0, -1.0 }; int i, k;
    for (i = 0; i < m; ++i) { double* t = i & 1 ? q : p; double c = -2.0 * cos(w[i]); for (k = 19; k >= 0; --k) t[k] += (k > 0 ? c * t[k - 1] : 0.0) + (k > 1 ? t[k - 2] : 0.0); }
    float lpc[17], lsp[17]; for (i = 0; i < m; ++i) lpc[i] = (float)((p[i + 1] + q[i + 1]) / 2); for (i = 0; i < 17; ++i) lsp[i] = 9.0f;
    bool ok = vorbis_lpc_to_lsp(lpc, lsp, m) == 0;
    for (i = 0; i < m; ++i) ok &= Close(lsp[i], w[i]) != 0;
    return ok && lsp[m] == 9.0f;
}

int main()
{
    static const double four[4] = { 0.4, 0.9, 1.7, 2.6 }, eight[8] = { 0.3, 0.6, 1.0, 1.3, 1.7, 2.0, 2.4, 2.8 };
    bool ok = Turn(four, 4) && Turn(eight, 8);
    std::printf(ok ? "00ca4160_TEST PASS\n" : "00ca4160_TEST FAIL\n");
    return ok ? 0 : 1;
}
