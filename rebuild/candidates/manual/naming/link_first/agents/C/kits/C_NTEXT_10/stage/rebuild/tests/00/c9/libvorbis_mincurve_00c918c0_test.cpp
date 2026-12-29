// Behaviour test for 0x00C918C0 min_curve(c, c2) of psy.c: the smaller of two 56-point curves, into c, linked with the row object.
#include <cstdio>
extern "C" void __cdecl min_curve_caller(float* c, float* c2);

int main()
{
    float c[58], c2[58]; int i;
    for (i = 0; i < 58; ++i) { c[i] = (float)i; c2[i] = (float)(55 - i); }
    c[56] = c[57] = 5.0f; c2[56] = 1.0f; c2[57] = 9.0f;
    min_curve_caller(c, c2);
    bool ok = c[56] == 5.0f && c[57] == 5.0f;
    for (i = 0; i < 56; ++i) ok &= c[i] == (float)(i < 55 - i ? i : 55 - i) && c2[i] == (float)(55 - i);
    std::printf(ok ? "00c918c0_TEST PASS\n" : "00c918c0_TEST FAIL\n");
    return ok ? 0 : 1;
}
