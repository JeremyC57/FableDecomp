// Behaviour test for 0x00C89B60 CFloatShortReverbModule::ProcessInput_MixInputs_SseOptimisation -- two input taps added to the block, then the block to the output; the row's own
// source is compiled in
#include <cstdio>
#include <cstring>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c8/CFloatShortReverbModule_ProcessInputMixInputsSseOptimisation_00c89b60.cpp"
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
void CReverbFns::ScaleAddSamples(float* d, const CFloatCyclicBuffer* ring, const unsigned int pos, const float gain, const unsigned int n) { for (unsigned int i = 0; i < n; i++) d[i] += At(ring, pos, i) * gain; }
static bool nearly(float a, float b) { float d = a - b; if (d < 0) d = -d; return d < 1e-3f; }
int main()
{
    CReverbFns ops;
    CReverbDspProcessor::m_pDSP = &ops;
    float hist[16];
    for (int i = 0; i < 16; i++) hist[i] = (float)i;
    CFloatCyclicBuffer h; h.m_pBase = hist; h.m_uiLength = 16; h.m_uiWriteCursor = 2;   // block start = 2 - 4 wraps to 14
    CFloatShortReverbModuleParams p;
    p.m_auiInputDelay[0] = 1; p.m_auiInputDelay[1] = 3;            // taps at 13 and 11
    p.m_afInputGain[0] = 1.0f; p.m_afInputGain[1] = 2.0f;
    p.m_fOutputGain = 0.5f;
    float block[4] = { 0, 0, 0, 0 }, chan[4] = { 10, 10, 10, 10 };
    static double store[sizeof(CFloatShortReverbModule) / 8 + 1];
    CFloatShortReverbModule& t = *reinterpret_cast<CFloatShortReverbModule*>(store);
    t.ProcessInput_MixInputs_SseOptimisation(&p, &h, block, chan, 4);
    int ok = !g_outside;
    for (int i = 0; i < 4; i++) {
        float want = hist[(13 + i) % 16] * 1.0f + hist[(11 + i) % 16] * 2.0f;
        if (!nearly(block[i], want) || !nearly(chan[i], 10.0f + want * 0.5f)) ok = 0;
    }
    if (!ok) { std::printf("00c89b60_TEST FAIL\n"); return 1; }
    std::printf("00c89b60_TEST PASS\n");
    return 0;
}
