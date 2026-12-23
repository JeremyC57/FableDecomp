// Behaviour test for 0x00C74CE0 CFloatFilter::Process -- one filter pass over the row's own history, then the gain when it is not unity; the row's own source is compiled in
#include <cstdio>
#include <cstring>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CFloatFilter_Process_00c74ce0.cpp"
#undef private
#undef protected
static int fail() { std::printf("00c74ce0_TEST FAIL\n"); return 1; }
static bool nearly(float a, float b) { float d = a - b; if (d < 0) d = -d; return d < 1e-3f; }
// The mixer: plain loops, one kind of call per member.
CReverbFns::eReverbType CReverbFns::Type() { return eReverb_Float; }
void CReverbFns::ScaleSamples(float* p, const float gain, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) p[i] *= gain; }
void CReverbFns::ScaleSamples(float* d, const float* s, const float gain, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] = s[i] * gain; }
void CReverbFns::ScaleSamples(float* d, const float* s, float gain, float step, unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] = s[i] * (gain + i * step); }
void CReverbFns::ScaleAddSamples(float* d, const float* s, float gain, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] += s[i] * gain; }
void CReverbFns::ScaleAddSamples(float* d, const float* s, float gain, const float step, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] += s[i] * (gain + i * step); }
void CReverbFns::ApplyFilterOrder2(float*, const float*, const float*, const float*, float*, const unsigned int) { }
CReverbFns* CReverbDspProcessor::m_pDSP = 0;
static int g_scales = 0;
void CReverbFns::ScaleSamples(float* p, float gain, float step, unsigned int n) { ++g_scales; for (unsigned int i = 0; i < n; ++i) p[i] *= gain + i * step; }
void CReverbFns::AddSamples(float* d, const float* s, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] += s[i]; }
static const float* g_a; static const float* g_b; static float* g_history; static bool g_valid; static unsigned int g_count;
void CFloatFilter::ApplyFilter(const float* a, const float* b, float* history, const float* source, float* block, bool valid, unsigned int count)
{
    g_a = a; g_b = b; g_history = history; g_valid = valid; g_count = count;
    for (unsigned int i = 0; i < count; ++i) block[i] = source[i] * a[0];
}
int main()
{
    CReverbFns ops; CReverbDspProcessor::m_pDSP = &ops;
    CFloatFilterParams params;
    params.m_fGain = 1.0f;
    for (int i = 0; i < 3; ++i) { params.m_fA[i] = 0.5f; params.m_fB[i] = 0.75f; }
    float source[4] = { 1, 2, 3, 4 }, block[5] = { 0, 0, 0, 0, 9 };
    double store[3] = { 0, 0, 0 };
    CFloatFilter& filter = *reinterpret_cast<CFloatFilter*>(store);
    filter.Process(&params, source, block, true, 4);
    if (g_a != params.m_fA || g_b != params.m_fB || g_history != filter.m_fHistoryData || !g_valid || g_count != 4) return fail();
    for (int i = 0; i < 4; ++i) if (!nearly(block[i], source[i] * 0.5f)) return fail();
    params.m_fGain = 2.0f;                                   // a gain other than unity scales the block
    filter.Process(&params, source, block, false, 4);
    if (g_valid) return fail();
    for (int i = 0; i < 4; ++i) if (!nearly(block[i], source[i])) return fail();
    if (block[4] != 9 || g_scales != 0) return fail();       // the constant gain, not the ramp
    std::printf("00c74ce0_TEST PASS\n");
    return 0;
}
