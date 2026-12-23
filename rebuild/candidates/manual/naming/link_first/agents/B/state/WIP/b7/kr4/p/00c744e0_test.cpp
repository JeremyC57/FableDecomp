// Behaviour test for 0x00C744E0 CFloatFilter::Clear -- the four history values go back to 1.0f; the row's own source is compiled in
#include <cstdio>
#include <cstring>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CFloatFilter_Clear_00c744e0.cpp"
#undef private
#undef protected
int main()
{
    double store[4] = { 0, 0, 0, 7 };
    CFloatFilter& g = *reinterpret_cast<CFloatFilter*>(store);
    for (int i = 0; i < 4; ++i) g.m_fHistoryData[i] = 0.25f * i;
    g.Clear();
    int ok = g.m_fHistoryData[0] == 1.0f && g.m_fHistoryData[1] == 1.0f && g.m_fHistoryData[2] == 1.0f && g.m_fHistoryData[3] == 1.0f && sizeof(CFloatFilter) == 0x14;
    ok = ok && *reinterpret_cast<long*>(store) == 0 && store[3] == 7 && reinterpret_cast<long*>(store)[5] == 0;   // nothing beside the history changes
    std::printf(ok ? "00c744e0_TEST PASS\n" : "00c744e0_TEST FAIL\n");
    return ok ? 0 : 1;
}
