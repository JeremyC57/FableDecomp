// Behaviour test for 0x00C6B8C0 CSalSwFilter::ProcessLPFade (production-linked: the row object supplies ProcessLPFade; this test
//   defines the public ProcessLP as the harness entry, a member and so allowed to call the private fade).
#define FABLE_RETAIL_CSALSWFILTER_VOICE_PORT30
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwFilter.h"
#include "engine/CodaCaps.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
_CCAPS g_SalCaps;
struct FilterState { float F, Q, G, NF, NQ, NG, Z0, Z1; unsigned int fade; };
void CSalSwFilter::ProcessLP(short* p, unsigned int n) { ProcessLPFade(p, n); }
static int g_fail = 0;
static void check(int ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); g_fail = 1; } }
// independent reference: round half to even (the x87 default mode a bare fistp uses), then truncation toward zero
static long ref_rne(double v) { double f = floor(v); double d = v - f; long r = (long)f; if (d > 0.5 || (d == 0.5 && (r & 1))) ++r; return r; }
static long ref_trunc(double v) { long r = ref_rne(v - 0.5); if (r < 0) ++r; return r; }
static void ref_svf(float f, float q, float* z0, float* z1, const short* in, short* out, int n)
{
    for (int i = 0; i < n; ++i) {
        *z0 = f * (((float)in[i] - *z1) - q * *z0) + *z0;
        *z1 = f * *z0 + *z1;
        long o = ref_trunc(*z1);
        out[i] = (short)(o > 0x7fff ? 0x7fff : (o < -0x8000 ? -0x8000 : o));
    }
}
int main()
{
    if (sizeof(CSalSwFilter) != sizeof(FilterState)) { printf("FAIL size\n"); return 1; }
    g_SalCaps.SWMixer.nFrameStepSamples = 128;
    FilterState s; memset(&s, 0, sizeof(s));
    CSalSwFilter* f = reinterpret_cast<CSalSwFilter*>(&s);
    short in[6] = { 100, 100, -50, 0, 300, 7 }, a[6], b[6];
    memcpy(a, in, sizeof(a));
    s.F = s.NF = 0.5f; s.Q = s.NQ = 0.25f; s.fade = 0;      // equal endpoints: the fade reduces to the steady filter
    f->ProcessLP(a, 6);
    float z0 = 0, z1 = 0; ref_svf(0.5f, 0.25f, &z0, &z1, in, b, 6);
    check(memcmp(a, b, sizeof(a)) == 0 && s.Z0 == z0 && s.Z1 == z1, "filter");
    check(a[0] == 24 && a[1] == 65, "24.5 -> 24 and 65.125 -> 65 (ties to even)");
    check(s.fade == 0, "the fade itself leaves m_nFadeSamples to the caller");
    s.F = s.NF = 0.0f; s.Z1 = 40000.0f; a[0] = 1; f->ProcessLP(a, 1); check(a[0] == 0x7fff, "clamp high");
    s.Z1 = -40000.0f; f->ProcessLP(a, 1); check(a[0] == -0x8000, "clamp low");
    // a real fade: F 0 -> 1 over the frame step; at sample i, t = (fade + i) / step, so sample 0 of fade 0 uses F = 0
    memset(&s, 0, sizeof(s)); s.F = 0.0f; s.NF = 1.0f; s.Q = s.NQ = 0.0f; s.fade = 0;
    a[0] = 1000; a[1] = 1000; f->ProcessLP(a, 2);
    check(a[0] == 0 && s.Z0 != 0.0f, "t = 0 then t = 1/128");      // F = 0 keeps Z1 at 0 for sample 0
    memset(&s, 0, sizeof(s)); s.F = 0.0f; s.NF = 1.0f; s.fade = 64; a[0] = 1000; f->ProcessLP(a, 1);
    check(a[0] == 250, "t = 64/128: F = 0.5, Z0 = 500, Z1 = 250");
    if (!g_fail) printf("00c6b8c0_TEST PASS\n");
    return g_fail;
}
