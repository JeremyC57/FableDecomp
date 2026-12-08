// Behaviour test for 0x00C5AFC0 CSalSwBaseVoice::StereoFilter (production-linked: the row object supplies StereoFilter). The test
//   defines the public SetPlayCursor as the harness entry (called non-virtually on raw storage: no vtable, no constructor) and
//   counting ProcessLP / ProcessEQ stubs that tell the two m_Filter entries apart.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwBaseVoice.h"
#include <stdio.h>
#include <string.h>
static int g_lp[3], g_eq[3], g_n;
static const CSalSwFilter* g_f0;
static unsigned int g_status;
static short g_buf[4];
static int idx(const CSalSwFilter* f) { return f == g_f0 ? 0 : (f == g_f0 + 1 ? 1 : 2); }
void CSalSwFilter::ProcessLP(short* p, unsigned int n) { ++g_lp[idx(this)]; g_n = (p == g_buf) ? (int)n : -1; }
void CSalSwFilter::ProcessEQ(short* p, unsigned int n) { ++g_eq[idx(this)]; g_n = (p == g_buf) ? (int)n : -1; }
void CSalSwBaseVoice::SetPlayCursor(unsigned int nChannel)
{
    g_f0 = &m_Filter[0];
    m_ffStatus = g_status;
    StereoFilter(g_buf, 4, nChannel);
}
static void run(CSalSwBaseVoice* v, unsigned int status, unsigned int ch) { g_status = status; v->CSalSwBaseVoice::SetPlayCursor(ch); }
int main()
{
    static double storage[(sizeof(CSalSwBaseVoice) + 7) / 8];
    memset(storage, 0, sizeof(storage));
    CSalSwBaseVoice* v = reinterpret_cast<CSalSwBaseVoice*>(storage);
    run(v, 0x40000, 0); run(v, 0x40000, 1); run(v, 0x40000, 2);
    int ok = g_eq[0] == 1 && g_lp[0] == 0 && g_eq[1] == 0 && g_lp[1] == 0 && g_n == 4;
    run(v, 0x100000 | 0x20000, 0); run(v, 0x100000 | 0x20000, 1);     // 0x20000 enables channel 0 and selects LP for both
    ok = ok && g_lp[0] == 1 && g_lp[1] == 1 && g_eq[1] == 0;
    run(v, 0x80000, 1); run(v, 0x80000, 0);
    ok = ok && g_lp[1] == 2 && g_eq[0] == 1 && g_lp[0] == 1;
    run(v, 0x1e0000, 2); run(v, 0, 0); run(v, 0, 1);
    ok = ok && g_lp[2] == 0 && g_eq[2] == 0 && g_lp[0] + g_eq[0] == 2 && g_lp[1] + g_eq[1] == 2;
    if (!ok) { printf("00c5afc0_TEST FAIL\n"); return 1; }
    printf("00c5afc0_TEST PASS\n");
    return 0;
}
