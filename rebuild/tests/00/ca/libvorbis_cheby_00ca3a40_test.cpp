// Behaviour test for 0x00CA3A40 cheby(g, ord) of lsp.c: a symmetric polynomial to Chebyshev form, in place, linked with the row object.
#include <cstdio>
extern "C" void __cdecl cheby_caller(float* g, int ord);

int main()
{
    float g[4] = { 2.0f, 1.0f, 1.0f, 9.0f };
    cheby_caller(g, 2);
    bool ok = g[0] == 0.0f && g[1] == 1.0f && g[2] == 2.0f && g[3] == 9.0f;
    float h[4] = { 4.0f, 0.0f, 0.0f, 1.0f };
    cheby_caller(h, 3);
    ok &= h[0] == 2.0f && h[1] == -3.0f && h[2] == 0.0f && h[3] == 4.0f;
    float k[2] = { 4.0f, 5.0f };
    cheby_caller(k, 1);
    ok &= k[0] == 2.0f && k[1] == 5.0f;
    std::printf(ok ? "00ca3a40_TEST PASS\n" : "00ca3a40_TEST FAIL\n");
    return ok ? 0 : 1;
}
