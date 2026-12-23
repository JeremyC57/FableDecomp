// Behaviour test for 0x00C75670 CFloatLongReverb::Clear -- the three input filters and both modules are cleared; the write cursors stay; the row's own source is compiled in
#include <cstdio>
#include <cstring>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CFloatLongReverb_Clear_00c75670.cpp"
#undef private
#undef protected
static int fail() { std::printf("00c75670_TEST FAIL\n"); return 1; }
static int g_clears = 0;
void CFloatFilter::Clear() { ++g_clears; for (int i = 0; i < 4; ++i) m_fHistoryData[i] = 1.0f; }
int main()
{
    static float d0[4] = { 1, 2, 3, 4 }, d1[4] = { 5, 6, 7, 8 };
    static double store[sizeof(CFloatLongReverb) / 8 + 1];
    CFloatLongReverb& reverb = *reinterpret_cast<CFloatLongReverb*>(store);
    for (int i = 0; i < 3; ++i) for (int g = 0; g < 4; ++g) reverb.m_filter[i].m_fHistoryData[g] = 0.5f;
    reverb.m_longReverbModule[0].m_Buffer.m_pBase = d0; reverb.m_longReverbModule[0].m_Buffer.m_uiLength = 4; reverb.m_longReverbModule[0].m_Buffer.m_uiWriteCursor = 2;
    reverb.m_longReverbModule[1].m_Buffer.m_pBase = d1; reverb.m_longReverbModule[1].m_Buffer.m_uiLength = 3; reverb.m_longReverbModule[1].m_Buffer.m_uiWriteCursor = 1;
    for (int j = 0; j < 2; ++j) for (int g = 0; g < 4; ++g) reverb.m_longReverbModule[j].m_Filter.m_fHistoryData[g] = 0.0f;
    reverb.Clear();
    for (int i = 0; i < 3; ++i) for (int g = 0; g < 4; ++g) if (reverb.m_filter[i].m_fHistoryData[g] != 1.0f) return fail();
    for (int j = 0; j < 2; ++j) for (int g = 0; g < 4; ++g) if (reverb.m_longReverbModule[j].m_Filter.m_fHistoryData[g] != 1.0f) return fail();
    for (int k = 0; k < 4; ++k) if (d0[k] != 0.0f) return fail();
    if (d1[0] != 0.0f || d1[1] != 0.0f || d1[2] != 0.0f || d1[3] != 8.0f || g_clears != 5) return fail();
    if (reverb.m_longReverbModule[0].m_Buffer.m_uiWriteCursor != 2 || reverb.m_longReverbModule[1].m_Buffer.m_uiWriteCursor != 1) return fail();   // Clear leaves the cursors
    std::printf("00c75670_TEST PASS\n");
    return 0;
}
