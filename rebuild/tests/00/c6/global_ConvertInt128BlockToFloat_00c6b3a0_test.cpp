// Behaviour test for 0x00C6B3A0: salFrameIntToFloat(dest, source) -- turns 128 integers into floats
// Without SIMD, with SSE and with SSE2, the processor looked up before or in the call; the exception flags tell whether SIMD ran; halves, negative numbers; guards on both sides.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" { bool g_ready, g_sse, g_sse2; int g_calls; }
#pragma comment(linker, "/alternatename:?m_bInitialized@CSalCpuInfo@@0_NA=_g_ready")
#pragma comment(linker, "/alternatename:?m_bHasSSE@CSalCpuInfo@@0_NA=_g_sse")
#pragma comment(linker, "/alternatename:?m_bHasSSE2@CSalCpuInfo@@0_NA=_g_sse2")
static int g_mode;
extern "C" void __cdecl Detect() { ++g_calls; g_sse2 = g_mode == 2; g_sse = g_mode >= 1; g_ready = true; }
#pragma comment(linker, "/alternatename:?Initialize@CSalCpuInfo@@CAXXZ=_Detect")
static float* Align(char* memory) { return (float*)(((unsigned long)memory + 15) & ~15UL); }

extern "C" void __cdecl CFunction(float* dest, const long* source);
#pragma comment(linker, "/alternatename:_CFunction=_salFrameIntToFloat")
int main()
{
    static char m1[600], m2[600]; long* source = (long*)Align(m1); float* dest = Align(m2) + 4;
    for (g_mode = 0; g_mode < 3; ++g_mode) for (int k = 0; k < 2; ++k) {
        int i; for (i = 0; i < 128; ++i) source[i] = (i - 60) * 1000003; memset(m2, 0x5A, sizeof m2); if (k) Detect(); else { g_ready = false; g_sse = g_sse2 = false; } g_calls = 0; _mm_setcsr(_mm_getcsr() & ~0x3F); (FillStack(), CFunction)(dest, source);
        CHECK(g_calls == !k && ((_mm_getcsr() & 0x20) != 0) == (g_mode != 0)); for (i = 0; i < 128; ++i) { float want = (float)((i - 60) * 1000003); if (memcmp(&dest[i], &want, 4)) { CHECK(!"number"); break; } } CHECK(((long*)dest)[-1] == 0x5A5A5A5A && ((long*)dest)[128] == 0x5A5A5A5A);
    }
    printf(g_fails ? "00c6b3a0_TEST FAIL\n" : "00c6b3a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
