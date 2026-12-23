// Behaviour test for 0x00C896C0 CFloatShortReverbModule::Create -- size the buffer as (length + 131) & ~3 floats, take and clear it from the memory pointer, clear the filter, add up the
// bytes; without memory only the bytes count. The row's own source is compiled in.
#include <cstdio>
#include <cstring>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c8/CFloatShortReverbModule_Create_00c896c0.cpp"
#undef private
#undef protected
static int g_clears = 0;
void CFloatFilter::Clear() { ++g_clears; for (int i = 0; i < 4; ++i) m_fHistoryData[i] = 1.0f; }
int main()
{
    static double sa[sizeof(CFloatShortReverbModule) / 8 + 1], sb[sizeof(CFloatShortReverbModule) / 8 + 1];
    CFloatShortReverbModule& a = *reinterpret_cast<CFloatShortReverbModule*>(sa); CFloatShortReverbModule& b = *reinterpret_cast<CFloatShortReverbModule*>(sb);
    int bytes = 0;
    void* none = 0;
    a.m_Buffer.m_pBase = 0; a.m_iMyFaderToken = 99;
    a.Create(5, none, &bytes, 3);             // (5 + 131) & ~3 = 136 floats
    b.Create(10, none, &bytes, 4);            // (10 + 131) & ~3 = 140 floats
    int ok = bytes == (136 + 140) * 4 && none == 0 && a.m_iMyFaderToken == 99 && a.m_Buffer.m_pBase == 0 && g_clears == 0;
    static float block[276 + 8];
    for (int i = 0; i < 284; i++) block[i] = 7.0f;
    void* cursor = block;
    int bytes2 = 0;
    a.m_Buffer.m_uiWriteCursor = 55;
    a.Create(5, cursor, &bytes2, 3);
    b.Create(10, cursor, &bytes2, 4);
    ok = ok && bytes2 == bytes && cursor == block + 276 && g_clears == 2
        && a.m_Buffer.m_pBase == block && a.m_Buffer.m_uiLength == 136 && a.m_Buffer.m_uiWriteCursor == 0 && a.m_iMyFaderToken == 3
        && b.m_Buffer.m_pBase == block + 136 && b.m_Buffer.m_uiLength == 140 && b.m_iMyFaderToken == 4 && a.m_Filter.m_fHistoryData[2] == 1.0f;
    for (int i = 0; ok && i < 276; i++) if (block[i] != 0.0f) ok = 0;
    ok = ok && block[276] == 7.0f;
    if (!ok) { std::printf("00c896c0_TEST FAIL\n"); return 1; }
    std::printf("00c896c0_TEST PASS\n");
    return 0;
}
