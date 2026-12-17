#if !defined(_MSC_VER) && !defined(FABLE_PORTABLE)
#define FABLE_PORTABLE   // a non-MSVC build takes the helpers' plain C++ twins
#endif
#include "libpk/Pow10.h"
#include <cstdio>
#include <math.h>
// behaviour test of Pow10_00c5c0b0 (0x00c5c0b0): libpk's x87 2^(x*log2 10) block, i.e. 10^x in single precision
namespace SalSw2DVoice {
#ifdef _MSC_VER
float __cdecl sal_alog(float x)
{
    float scale; float result; float whole; float log2of10 = 3.32192802f; float one = 1.0f;
    LIBPK_POW10_BLOCK(log2of10, x, whole, scale, one, result);
    return result;
}
#else
float sal_alog(float x) { return (float)pow(10.0, (double)x); }   // the block computes 2^(whole) * 2^(frac) of x*log2(10)
#endif
} // namespace SalSw2DVoice
using SalSw2DVoice::sal_alog;
static bool Near(float a, float b) { float d = a - b; if (d < 0) d = -d; return d <= 1e-4f * (b < 0 ? -b : b) + 1e-6f; }
int main()
{
    bool ok = Near(sal_alog(0.0f), 1.0f) && Near(sal_alog(1.0f), 10.0f) && Near(sal_alog(2.0f), 100.0f)
           && Near(sal_alog(-1.0f), 0.1f) && Near(sal_alog(0.5f), 3.16227766f) && Near(sal_alog(-2.5f), 0.00316227766f);
    std::printf(ok ? "00c5c0b0_TEST PASS\n" : "00c5c0b0_TEST FAIL\n");
    return ok ? 0 : 1;
}