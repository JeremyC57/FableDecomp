// Behaviour test of CSalSwBaseVoice::Create (0x00C5A1D0), linked against the row object, over the shared headers: the sample-rate
// converter is reset (m_uiSrcRate +0x1E8 = 0x1000, m_uiSrcCount +0x1EC = 0), the mix-buffer pointer +0xD8 is cleared, and the base
// CSalBaseVoice::Create (stubbed here) gets the same voice and source and supplies the result.
// Pass: STEALTH_ONCREATE_OK
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"
#include <cstdio>
static int g_baseCalls; static void* g_baseThis; static const CCodaSource* g_baseSource; static int g_baseResult;
int CSalBaseVoice::Create(const CCodaSource* pcSource) { ++g_baseCalls; g_baseThis = this; g_baseSource = pcSource; return g_baseResult; }
static unsigned int g_voice[0x1f0 / 4];
int main()
{
    CSalSwBaseVoice* v = reinterpret_cast<CSalSwBaseVoice*>(g_voice);
    const CCodaSource* src = reinterpret_cast<const CCodaSource*>(0x1234);
    g_voice[0xd8 / 4] = 0xDEAD; g_voice[0x1e8 / 4] = 0xBEEF; g_voice[0x1ec / 4] = 0xCAFE; g_baseResult = 0;
    bool ok = v->CSalSwBaseVoice::Create(src) == 0 && g_voice[0x1e8 / 4] == 0x1000 && g_voice[0x1ec / 4] == 0 && g_voice[0xd8 / 4] == 0
           && g_baseCalls == 1 && g_baseThis == v && g_baseSource == src;
    g_baseResult = -7;
    ok = ok && v->CSalSwBaseVoice::Create(src) == -7 && g_baseCalls == 2;
    if (ok)
        std::printf("STEALTH_ONCREATE_OK\n");
    else
        std::printf("FAIL %x %x %x %d\n", g_voice[0x1e8 / 4], g_voice[0x1ec / 4], g_voice[0xd8 / 4], g_baseCalls);
    return 0;
}
