// Behaviour test for 0x00C6B7C0 CSalSwFilter::ProcessEQFade (production-linked: the row object supplies ProcessEQFade; this test
//   defines the public ProcessEQ as the harness entry, a member and so allowed to call the private fade).
#define FABLE_RETAIL_CSALSWFILTER_VOICE_PORT30
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwFilter.h"
#include "engine/CodaCaps.h"
#include <stdio.h>
#include <string.h>
_CCAPS g_SalCaps;
struct FilterState { float F, Q, G, NF, NQ, NG, Z0, Z1; unsigned int fade; };
void CSalSwFilter::ProcessEQ(short* p, unsigned int n) { ProcessEQFade(p, n); }
int main()
{
    if (sizeof(CSalSwFilter) != sizeof(FilterState)) { printf("00c6b7c0_TEST FAIL size\n"); return 1; }
    g_SalCaps.SWMixer.nFrameStepSamples = 128;
    FilterState s = { 0.5f, 1.0f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0 };
    CSalSwFilter* f = reinterpret_cast<CSalSwFilter*>(&s);
    short x[4] = { 100, -100, 32767, -32768 };
    f->ProcessEQ(x, 4);          /* zero gain: output is the input through libpk's truncation, round-half-even(v - 0.5) with
                                    negatives stepped up: 100 -> 100, -100 -> -99, 32767 -> 32766, -32768 -> -32767 (retail's quirk) */
    if (x[0] != 100 || x[1] != -99 || x[2] != 32766 || x[3] != -32767) { printf("00c6b7c0_TEST FAIL gain0\n"); return 1; }
    FilterState h = { 0.5f, 1.0f, 2.0f, 0.5f, 1.0f, 2.0f, 0.0f, 0.0f, 0 };
    short y[1] = { 1000 };
    reinterpret_cast<CSalSwFilter*>(&h)->ProcessEQ(y, 1);   /* high = 1000, out = 2*1000*1 + 1000 = 3000 */
    if (y[0] != 3000 || h.Z0 != 500.0f || h.Z1 != 250.0f || h.fade != 0) { printf("00c6b7c0_TEST FAIL gain2\n"); return 1; }
    FilterState c = { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 100.0f, 0.0f, 0.0f, 0 };
    short z[1] = { 1000 };
    reinterpret_cast<CSalSwFilter*>(&c)->ProcessEQ(z, 1);   /* F = 0 keeps the state; t = 0 so G = 0: output is the input */
    if (z[0] != 1000) { printf("00c6b7c0_TEST FAIL fade\n"); return 1; }
    c.fade = 64; c.F = c.NF = 0.5f; z[0] = 1000; c.Z0 = c.Z1 = 0.0f;
    reinterpret_cast<CSalSwFilter*>(&c)->ProcessEQ(z, 1);   /* t = 1/2: G = 50, high = 1000, out = 50*1000*1 + 1000 clamps */
    if (z[0] != 0x7fff) { printf("00c6b7c0_TEST FAIL clamp\n"); return 1; }
    printf("00c6b7c0_TEST PASS\n"); return 0;
}
