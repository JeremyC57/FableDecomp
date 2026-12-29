// Behaviour test for 0x00C59960: CSalBaseVoice::PanToGains(pan, left, right) -- the linear pan law; a mono output ignores the pan
// Pans from -1 to 1 at outputs 0 to 5.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" void __cdecl CFunction(float pan, float* left, float* right);
#pragma comment(linker, "/alternatename:_CFunction=?PanToGains@CSalBaseVoice@@KAXMAAM0@Z")
extern "C" { char g_sal[4]; void* g_salPointer = g_sal; }
#pragma comment(linker, "/alternatename:?g_pSal@@3PAVCSalPlatform@@A=_g_salPointer")
static int g_config;
extern "C" int __fastcall GetConfig(void* sal) { CHECK(sal == g_sal); return g_config; }
#pragma comment(linker, "/alternatename:?GetOutputConfig@CSalPlatform@@QAE?AW4COUTPUTCONFIG@@XZ=@GetConfig@4")
int main()
{
    for (g_config = 0; g_config < 6; ++g_config) for (int k = -4; k <= 4; ++k) {
        float pan = k * 0.25f, left = 9, right = 9; (FillStack(), CFunction)(pan, &left, &right); if (g_config == 2) pan = 0; CHECK(left == (pan > 0 ? 1.0f - pan : 1.0f) && right == (pan > 0 ? 1.0f : 1.0f + pan));
    }
    printf(g_fails ? "00c59960_TEST FAIL\n" : "00c59960_TEST PASS\n");
    return g_fails ? 1 : 0;
}
