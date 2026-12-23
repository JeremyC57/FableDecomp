// Behaviour test for 0x00C891A0 CFloatLongReverbModule::Process -- checked against a sample-by-sample reference: four wrapped input taps, scaled crossfeed copy, own feedback, filter
// write-back split at the buffer's end, scaled output, cursor. The row's own source is compiled in.
#include <cmath>
#include <cstdio>
#include <cstring>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c8/CFloatLongReverbModule_Process_00c891a0.cpp"
#undef private
#undef protected
static bool g_outside = false;                       // a position past the buffer's end was asked for
static float& At(const CFloatCyclicBuffer* ring, unsigned int pos, unsigned int i) { if (pos >= ring->m_uiLength) g_outside = true; return ring->m_pBase[(pos + i) % ring->m_uiLength]; }
// The mixer: plain loops, one kind of call per member.
CReverbFns::eReverbType CReverbFns::Type() { return eReverb_Float; }
void CReverbFns::ScaleSamples(float* p, const float gain, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) p[i] *= gain; }
void CReverbFns::ScaleSamples(float* d, const float* s, const float gain, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] = s[i] * gain; }
void CReverbFns::ScaleSamples(float* p, float gain, float step, unsigned int n) { for (unsigned int i = 0; i < n; ++i) p[i] *= gain + i * step; }
void CReverbFns::ScaleSamples(float* d, const float* s, float gain, float step, unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] = s[i] * (gain + i * step); }
void CReverbFns::AddSamples(float* d, const float* s, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] += s[i]; }
void CReverbFns::ScaleAddSamples(float* d, const float* s, float gain, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] += s[i] * gain; }
void CReverbFns::ScaleAddSamples(float* d, const float* s, float gain, const float step, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] += s[i] * (gain + i * step); }
void CReverbFns::ApplyFilterOrder2(float*, const float*, const float*, const float*, float*, const unsigned int) { }
CReverbFns* CReverbDspProcessor::m_pDSP = 0;
void CReverbFns::CopySamples(float* d, const CFloatCyclicBuffer* ring, const unsigned int pos, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] = At(ring, pos, i); }
void CReverbFns::AddSamples(float* d, const CFloatCyclicBuffer* ring, const unsigned int pos, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] += At(ring, pos, i); }
static int g_calls = 0;
void CFloatFilter::Process(const CFloatFilterParams* params, const float* source, float* block, bool valid, unsigned int count)
{ ++g_calls; if (!valid) g_calls += 100; for (unsigned int i = 0; i < count; ++i) block[i] = source[i] * params->m_fGain; }
static int run(unsigned int histPos, unsigned int ownPos, unsigned int count)
{
    float hist[64]; float own[24]; float ownRef[24];
    for (int i = 0; i < 64; ++i) hist[i] = (float)((i * 37) % 23) - 11.0f;
    for (int i = 0; i < 24; ++i) own[i] = ownRef[i] = (float)((i * 13) % 7) * 0.5f;
    CFloatCyclicBuffer history; history.m_pBase = hist; history.m_uiLength = 64; history.m_uiWriteCursor = histPos;
    CFloatLongReverbModuleParams p;
    p.m_auiInputDelay[0] = 3; p.m_auiInputDelay[1] = 10; p.m_auiInputDelay[2] = 0; p.m_auiInputDelay[3] = 50;
    p.m_fInputGain = 0.5f; p.m_fCrossfeedGain = 2.0f; p.m_fFeedbackFilter.m_fGain = 0.25f; p.m_uiFeedbackDelay = 5; p.m_fOutputGain = 3.0f;
    double store[sizeof(CFloatLongReverbModule) / 8 + 1] = { 0 };
    CFloatLongReverbModule& st = *reinterpret_cast<CFloatLongReverbModule*>(store); st.m_Buffer.m_pBase = own; st.m_Buffer.m_uiLength = 24; st.m_Buffer.m_uiWriteCursor = ownPos; g_calls = 0;
    float out[16]; float mix[16];
    for (int i = 0; i < 16; ++i) { out[i] = -99.0f; mix[i] = 1.0f; }
    st.Process(&p, &history, out, mix, count);
    /* reference */
    unsigned int start = (histPos + 64 - count) % 64;
    for (unsigned int i = 0; i < count; ++i)
    {
        float sum = 0.0f;
        for (int t = 0; t < 4; ++t) sum += hist[(start + 64 - p.m_auiInputDelay[t] + i) % 64];
        if (std::fabs(out[i] - sum * 2.0f) > 1e-4f) return 0;
        float b = sum * 0.5f + ownRef[(ownPos + 24 - 5 + i) % 24];
        float w = b * 0.25f;
        if (std::fabs(own[(ownPos + i) % 24] - w) > 1e-4f) return 0;
        if (std::fabs(mix[i] - (1.0f + b * 3.0f)) > 1e-4f) return 0;
    }
    if (st.m_Buffer.m_uiWriteCursor != (ownPos + count) % 24) return 0;
    if (g_calls != ((ownPos + count > 24) ? 2 : 1)) return 0;
    return !g_outside;
}
int main()
{
    CReverbFns ops; CReverbDspProcessor::m_pDSP = &ops;
    int fails = 0;
    if (!run(20, 2, 8)) fails |= 1;        /* no wrap anywhere */
    if (!run(3, 20, 8)) fails |= 2;        /* input start wraps, own buffer splits at its end */
    if (!run(3, 21, 8)) fails |= 16;       /* the split parts have different sizes */
    if (!run(40, 16, 8)) fails |= 4;       /* own write ends exactly at the buffer's end: one filter pass, cursor wraps to 0 */
    if (!run(8, 0, 16)) fails |= 8;        /* start wraps to the last eight samples, delay wraps backwards */
    std::printf(fails ? "00c891a0_TEST FAIL %d\n" : "00c891a0_TEST PASS\n", fails);
    return fails != 0;
}
