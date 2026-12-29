// Behaviour test for 0x00C1BDA0: CFloatPair::GetAttenuation(distance)
// Beyond and at the far distance 0, inside and at the near one 1, between them the power of the way that is left, with two exponents.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" float __fastcall Function(void* self, void*, float distance);
#pragma comment(linker, "/alternatename:@Function@12=?GetAttenuation@CFloatPair@@QBEMM@Z")
extern "C" { float g_exponent = 1.0f; }
#pragma comment(linker, "/alternatename:?g_falloffExponent@@3MA=_g_exponent")
int main()
{
    static float pair[2] = { 10.0f, 30.0f }; CHECK(Function(pair, 0, 30.0f) == 0.0f && Function(pair, 0, 31.0f) == 0.0f && Function(pair, 0, 1000.0f) == 0.0f && Function(pair, 0, 10.0f) == 1.0f && Function(pair, 0, 9.0f) == 1.0f && Function(pair, 0, -5.0f) == 1.0f);
    for (int k = 0; k < 3; ++k) { g_exponent = k == 0 ? 1.0f : k == 1 ? 2.0f : 0.5f; for (int i = 11; i < 30; ++i) { double want = pow((30 - i) / 20.0, (double)g_exponent); CHECK(fabs(Function(pair, 0, (float)i) - want) < 1e-6); } }
    printf(g_fails ? "00c1bda0_TEST FAIL\n" : "00c1bda0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
