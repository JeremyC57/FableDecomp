// Behaviour test for 0x00C75CA0 CFloatShortReverb::Clear -- each module's buffer is zeroed over its own length and its filter cleared; the row's own source is compiled in
#include <cstdio>
#include <cstring>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CFloatShortReverb_Clear_00c75ca0.cpp"
#undef private
#undef protected
static int fail() { std::printf("00c75ca0_TEST FAIL\n"); return 1; }
static int g_clears = 0;
void CFloatFilter::Clear() { ++g_clears; for (int i = 0; i < 4; ++i) m_fHistoryData[i] = 1.0f; }
int main()
{
    static float data[4][5];
    static double store[sizeof(CFloatShortReverb) / 8 + 1];
    CFloatShortReverb& reverb = *reinterpret_cast<CFloatShortReverb*>(store);
    for (int i = 0; i < 4; ++i) {
        for (int k = 0; k < 5; ++k) data[i][k] = 1.0f + k;
        reverb.m_shortReverbModule[i].m_Buffer.m_pBase = data[i];
        reverb.m_shortReverbModule[i].m_Buffer.m_uiLength = 1 + i;          // module i clears its first i+1 samples
        for (int g = 0; g < 4; ++g) reverb.m_shortReverbModule[i].m_Filter.m_fHistoryData[g] = 0.25f;
    }
    reverb.Clear();
    for (int i = 0; i < 4; ++i) {
        for (int k = 0; k < 5; ++k)
            if (data[i][k] != (k <= i ? 0.0f : 1.0f + k)) return fail();
        for (int g = 0; g < 4; ++g) if (reverb.m_shortReverbModule[i].m_Filter.m_fHistoryData[g] != 1.0f) return fail();
    }
    if (g_clears != 4) return fail();
    std::printf("00c75ca0_TEST PASS\n");
    return 0;
}
