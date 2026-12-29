// Behaviour test for 0x00C70F80: CSalRenderHrtfSSE2::Params3DInit(filter, gain, fir) -- sets up one filter
// Two and four output channels; gains that give 0, numbers with a half (rounded to the even one), 32765, and more than 32767; both orders; delays from 0 to 45.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void* edx, void* filter, float gain, const void* fir);
#pragma comment(linker, "/alternatename:@Function@20=?Params3DInit@CSalRenderHrtfSSE2@@AAEXPAUFilterHrtfSSE2@@MPBUFirFilter@@@Z")
extern "C" { char g_sal[0x1D8]; void* g_salPointer = g_sal; }
#pragma comment(linker, "/alternatename:?g_pSal@@3PAVCSalPlatform@@A=_g_salPointer")
static char g_self[0xC6C], g_filter[0x2A4]; static unsigned short g_fir[26]; static long g_wantGain; static int g_calls;
extern "C" void __cdecl Scale(const short* source, long minor, short* coeffs, long gain) { CHECK((void*)source == (void*)g_fir && minor == (g_fir[25] & 7) && (long)coeffs == 0x1234560 && gain == g_wantGain); ++g_calls; }
#pragma comment(linker, "/alternatename:?BuildKernelRows8@@YAXPBFJPAFJ@Z=_Scale")
static long Round(double v) { double w = floor(v), f = v - w; if (f > 0.5 || (f == 0.5 && fmod(w, 2) != 0)) w += 1; return w > 32767 ? 32767 : (long)w; }
int main()
{
    static const float gains[7] = { 0.0f, 1.5f / 32767.0f, 2.5f / 32767.0f, 0.25f, 1.0f, 3.0f, 32765.0f / 32767.0f }; static const float shares[4] = { 0.0f, 0.5f, 1.0f, 0.1f };
    for (int k = 0; k < 7 * 4 * 4 * 4; ++k) for (int d = 0; d < 46; d += 9) {
        float gain = gains[k % 7], front = shares[k / 7 % 4], rear = shares[k / 28 % 4]; bool four = k / 112 % 2 != 0, reverse = k / 224 != 0; At<int>(g_sal, 0x1BC) = four ? 4 : 2; g_fir[25] = (unsigned short)d; memset(g_filter, 0x5A, sizeof g_filter); At<long>(g_filter, 0x290) = 0x1234560; At<bool>(g_filter, 0x2A1) = reverse;
        At<float>(g_self, 0x20) = 0.5f; At<float>(g_self, 0xC5C) = front; At<float>(g_self, 0xC60) = rear; float scaled = gain * 2 * 0.5f; float whole = scaled * 32767.0f; float f = whole * front, r = whole * rear;
        long gf = Round(f), gr = Round(r), main = four ? reverse ? gr : gf : Round(whole), aux = reverse ? gf : gr; g_wantGain = main; g_calls = 0; Function(g_self, 0, g_filter, gain * 2, g_fir);
        CHECK(g_calls == 1 && At<long>(g_filter, 0x294) == d && At<long>(g_filter, 0x29C) == (d & 7) && At<long>(g_filter, 0x298) == d - (d & 7) && At<bool>(g_filter, 0x2A0) == (main == 0) && At<bool>(g_filter, 0x2A1) == reverse);
        CHECK(At<unsigned short>(g_filter, 0x2A2) == (four && main ? (unsigned short)((unsigned long)aux * 32767 / main) : 0x5A5A));
    }
    printf(g_fails ? "00c70f80_TEST FAIL\n" : "00c70f80_TEST PASS\n");
    return g_fails ? 1 : 0;
}
