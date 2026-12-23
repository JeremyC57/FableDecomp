// Behaviour test for 0x00C74D30 CFloatFilter::Process with a fade: the fade starts by setting the new history to 1.0f; the old block is scaled from fraction * old gain down by
// gain / 512 per sample, the new block from (1 - fraction) * new gain up by gain / 512, the two are added; the new settings and history are adopted once the fade ends in this
// block. The row's own source is compiled in.
#include <cmath>
#include <cstdio>
#include <cstring>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CFloatFilter_Process_00c74d30.cpp"
#undef private
#undef protected
// The mixer: plain loops, one kind of call per member.
CReverbFns::eReverbType CReverbFns::Type() { return eReverb_Float; }
void CReverbFns::ScaleSamples(float* p, const float gain, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) p[i] *= gain; }
void CReverbFns::ScaleSamples(float* d, const float* s, const float gain, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] = s[i] * gain; }
void CReverbFns::ScaleSamples(float* d, const float* s, float gain, float step, unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] = s[i] * (gain + i * step); }
void CReverbFns::ScaleAddSamples(float* d, const float* s, float gain, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] += s[i] * gain; }
void CReverbFns::ScaleAddSamples(float* d, const float* s, float gain, const float step, const unsigned int n) { for (unsigned int i = 0; i < n; ++i) d[i] += s[i] * (gain + i * step); }
void CReverbFns::ApplyFilterOrder2(float*, const float*, const float*, const float*, float*, const unsigned int) { }
CReverbFns* CReverbDspProcessor::m_pDSP = 0;
static float g_lastGain[2], g_lastStep[2]; static int g_scaleCalls = 0, g_adds = 0;
void CReverbFns::ScaleSamples(float* p, float gain, float step, unsigned int n)
{ g_lastGain[g_scaleCalls] = gain; g_lastStep[g_scaleCalls] = step; ++g_scaleCalls; for (unsigned int i = 0; i < n; ++i) { p[i] *= gain; gain += step; } }
void CReverbFns::AddSamples(float* d, const float* s, const unsigned int n) { ++g_adds; for (unsigned int i = 0; i < n; ++i) d[i] += s[i]; }
static int g_filterCalls = 0; static const float* g_a[2]; static float* g_history[2]; static bool g_valid[2];
void CFloatFilter::ApplyFilter(const float* a, const float*, float* history, const float* source, float* block, bool valid, unsigned int count)
{ g_a[g_filterCalls] = a; g_valid[g_filterCalls] = valid; g_history[g_filterCalls++] = history; for (unsigned int i = 0; i < count; ++i) block[i] = source[i] * history[0]; }
static bool near_(float a, float b) { return std::fabs(a - b) < 1e-5f; }
static void set(CFloatFilterParams& p, float gain, const float* v) { p.m_fGain = gain; for (int i = 0; i < 3; ++i) { p.m_fA[i] = v[i]; p.m_fB[i] = v[3 + i]; } }

int main()
{
    int fails = 0;
    CReverbFns ops; CReverbDspProcessor::m_pDSP = &ops;
    double store[3] = { 0, 0, 0 };
    CFloatFilter& g = *reinterpret_cast<CFloatFilter*>(store); float* h = g.m_fHistoryData;
    h[0] = 0.5f; h[1] = 0.5f; h[2] = 9.0f; h[3] = 9.0f;
    const float ov[6] = { 1, 2, 3, 4, 5, 6 }, nv[6] = { 7, 8, 9, 10, 11, 12 };
    CFloatFilterParams oldP, newP; set(oldP, 2.0f, ov); set(newP, 4.0f, nv);
    float source[4] = { 1, 1, 1, 1 }, block[4];
    g.Process(&oldP, &newP, source, block, false, 4, 512);
    if (h[2] != 1.0f || h[3] != 1.0f) ++fails;                                                 // reset at fade start
    if (g_filterCalls != 2 || g_a[0] != newP.m_fA || g_history[0] != h + 2) ++fails;
    if (g_a[1] != oldP.m_fA || g_history[1] != h || g_valid[0] || g_valid[1]) ++fails;
    if (!near_(g_lastGain[0], 2.0f) || !near_(g_lastStep[0], -2.0f / 512)) ++fails;            // old: fraction 1
    if (!near_(g_lastGain[1], 0.0f) || !near_(g_lastStep[1], 4.0f / 512)) ++fails;             // new: 1 - fraction
    if (g_adds != 1) ++fails;
    if (!near_(block[1], 0.5f * (2.0f - 2.0f / 512) + 4.0f / 512)) ++fails;                    // 0.5 * (2 - 2/512) + 1 * (4/512)
    if (oldP.m_fGain != 2.0f || h[0] != 0.5f) ++fails;                                         // fade not over
    g_filterCalls = 0; g_scaleCalls = 0;                                                       // last block of the fade: the new settings are adopted
    h[3] = 0.75f;
    g.Process(&oldP, &newP, source, block, true, 4, 4);
    if (oldP.m_fGain != 4.0f || oldP.m_fB[2] != 12.0f) ++fails;
    if (h[0] != 1.0f || h[1] != 0.75f || !g_valid[0] || !g_valid[1]) ++fails;
    if (!near_(g_lastGain[0], 4.0f / 512 * 2.0f)) ++fails;
    std::printf(fails ? "00c74d30_TEST FAIL %d\n" : "00c74d30_TEST PASS\n", fails);
    return fails != 0;
}
