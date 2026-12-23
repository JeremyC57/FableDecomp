// Behaviour test for 0x00C76B60 CFloatEcho::Process -- delayed samples times the feedback gain, input plus echo written to the ring, echo added to the output times the depth, cursor
// moved on; checked sample by sample at three ring positions. The row's own source is compiled in.
#include <cstdio>
#include <cstring>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CFloatEcho_Process_00c76b60.cpp"
#undef private
#undef protected
static int fail() { std::printf("00c76b60_TEST FAIL\n"); return 1; }
static bool nearly(float a, float b) { float d = a - b; if (d < 0) d = -d; return d < 1e-3f; }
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
void CReverbFns::ScaleSamples(float* d, const CFloatCyclicBuffer* ring, unsigned int pos, float gain, unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] = At(ring, pos, i) * gain; }
void CReverbFns::CopySamples(CFloatCyclicBuffer* ring, const unsigned int pos, const float* s, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) At(ring, pos, i) = s[i]; }
void CReverbFns::AddSamples(CFloatCyclicBuffer* ring, const unsigned int pos, const float* s, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) At(ring, pos, i) += s[i]; }
static int run(unsigned int pos, unsigned int delay, float depth)
{
    float data[8], before[8], input[4] = { 10, 20, 30, 40 }, output[5] = { 1, 1, 1, 1, 7 };
    for (int k = 0; k < 8; ++k) before[k] = data[k] = 1.0f + k;
    double store[3] = { 0, 0, 0 };
    CFloatEcho& line = *reinterpret_cast<CFloatEcho*>(store);
    line.m_buffer.m_pBase = data; line.m_buffer.m_uiLength = 8; line.m_buffer.m_uiWriteCursor = pos;
    CFloatEchoParams params; params.m_uiFeedbackDelay = delay; params.m_fFeedbackGain = 0.5f; params.m_fDepth = depth;
    line.Process(&params, input, output, 4);
    unsigned int read = (pos + 8 - delay) % 8;
    for (unsigned int i = 0; i < 4; ++i) {
        float delayed = before[(read + i) % 8] * 0.5f;
        if (!nearly(data[(pos + i) % 8], input[i] + delayed)) return 0;
        if (!nearly(output[i], 1.0f + (depth != 0.0f ? delayed * depth : 0.0f))) return 0;
    }
    if (output[4] != 7 || g_outside) return 0;
    if (line.m_buffer.m_uiWriteCursor != (pos + 4) % 8) return 0;
    return 1;
}
int main()
{
    CReverbFns ops; CReverbDspProcessor::m_pDSP = &ops;
    if (!run(2, 3, 0.25f)) return fail();      // read position wraps below zero
    if (!run(6, 6, 0.25f)) return fail();      // ring wraps on write, position wraps past the end
    if (!run(5, 1, 0.0f)) return fail();       // dry: the output is left alone
    std::printf("00c76b60_TEST PASS\n");
    return 0;
}
