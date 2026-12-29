// Behaviour test for 0x00C6B260: salFrameFloatToInt(dest, source) -- rounds 128 floats to the nearest integers
// Without SIMD, with SSE and with SSE2, the processor looked up before or in the call; the exception flags tell whether SIMD ran; halves, negative numbers; guards on both sides; each of the four rounding modes stays as it was, and so do the registers.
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
static long Nearest(float f) { double d = f; long low = (long)d; if (d < low) --low; double rest = d - low; return rest > 0.5 || (rest == 0.5 && (low & 1)) ? low + 1 : low; }            // halves go to the even neighbour
static float Sample(int i, int round) { return (i - 64) * (round ? 0.5f : 1.25f) + (i % 7 == 3 ? 100000.0f : 0.0f); }

extern "C" void __cdecl CFunction(int* dest, const float* source);
#pragma comment(linker, "/alternatename:_CFunction=_salFrameFloatToInt")
// three values that the compiler holds in registers over the call: a function that does not give back the registers or the stack spoils them
extern "C" { long g_held[3] = { 0x1234567, 0x2345678, 0x3456789 }; }
#pragma optimize("gty", on)
static __declspec(noinline) bool Kept(int* dest, const float* source) { long x = g_held[0], y = g_held[1], z = g_held[2]; (FillStack(), CFunction)(dest, source); return x == g_held[0] && y == g_held[1] && z == g_held[2]; }
#pragma optimize("", on)
int main()
{
    static char m1[600], m2[600]; float* source = Align(m1); int* dest = (int*)Align(m2) + 4;
    for (g_mode = 0; g_mode < 3; ++g_mode) for (int m = 0; m < 4; ++m) for (int k = 0; k < 4; ++k) {
        int i; for (i = 0; i < 128; ++i) source[i] = Sample(i, k & 1); memset(m2, 0x5A, sizeof m2); g_calls = 0; if (k & 2) { Detect(); g_calls = 0; } else { g_ready = false; g_sse = g_sse2 = false; }
        unsigned int mode = g_mode ? m * 0x2000 : 0; _mm_setcsr(_mm_getcsr() & ~0x603F | mode); CHECK(Kept(dest, source)); if (g_mode) { CHECK((_mm_getcsr() & 0x6000) == mode); _mm_setcsr(_mm_getcsr() & ~0x6000); }
        CHECK(g_calls == !(k & 2) && ((_mm_getcsr() & 0x20) != 0) == (g_mode != 0)); for (i = 0; i < 128; ++i) if (dest[i] != Nearest(source[i])) { CHECK(!"number"); break; } CHECK(dest[-1] == 0x5A5A5A5A && dest[128] == 0x5A5A5A5A);
    }
    printf(g_fails ? "00c6b260_TEST FAIL\n" : "00c6b260_TEST PASS\n");
    return g_fails ? 1 : 0;
}
