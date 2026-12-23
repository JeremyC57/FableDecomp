// Behaviour test for 0x00C75C30 CFloatShortReverb::Create -- a sizing pass without memory, then a pass that lays out four buffers and numbers the fader tokens; the row's own
// source is compiled in
#include <cstdio>
#include <cstring>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CFloatShortReverb_Create_00c75c30.cpp"
#undef private
#undef protected
static int fail() { std::printf("00c75c30_TEST FAIL\n"); return 1; }
void CFloatShortReverbModule::Create(unsigned int length, void*& memory, int* bytes, int token)
{
    if (memory) { m_Buffer.m_pBase = static_cast<float*>(memory); m_Buffer.m_uiLength = length; m_Buffer.m_uiWriteCursor = 0; m_iMyFaderToken = token; memory = static_cast<float*>(memory) + length; }
    *bytes += length * sizeof(float);
}
int main()
{
    static float pool[64];
    const CFloatShortReverbConstants lengths[4] = { { 3 }, { 5 }, { 7 }, { 11 } };
    static double store[sizeof(CFloatShortReverb) / 8 + 1];
    CFloatShortReverb& reverb = *reinterpret_cast<CFloatShortReverb*>(store);
    reverb.m_uiNumOutputs = 99;
    for (int i = 0; i < 4; ++i) reverb.m_shortReverbModule[i].m_iMyFaderToken = 1234;
    void* memory = 0;
    int bytes = 0, index = 5;
    reverb.Create(2, lengths, memory, &bytes, index);            // sizing pass
    if (bytes != 26 * sizeof(float) || index != 9 || reverb.m_iMyFaderTokenMin != 5 || reverb.m_iMyFaderTokenMax != 9) return fail();
    if (reverb.m_uiNumOutputs != 99 || memory != 0) return fail();   // nothing kept without memory
    for (int i = 0; i < 4; ++i) if (reverb.m_shortReverbModule[i].m_iMyFaderToken != 1234) return fail();
    memory = pool; bytes = 0; index = 1;
    reverb.Create(2, lengths, memory, &bytes, index);            // memory pass
    if (reverb.m_uiNumOutputs != 2 || memory != pool + 26 || bytes != 26 * sizeof(float)) return fail();
    if (reverb.m_iMyFaderTokenMin != 1 || reverb.m_iMyFaderTokenMax != 5 || index != 5) return fail();
    float* expect = pool;
    for (int i = 0; i < 4; ++i) {
        CFloatShortReverbModule& m = reverb.m_shortReverbModule[i];
        if (m.m_iMyFaderToken != 1 + i || m.m_Buffer.m_pBase != expect || m.m_Buffer.m_uiLength != lengths[i].uiBufferLength) return fail();
        expect += lengths[i].uiBufferLength;
    }
    std::printf("00c75c30_TEST PASS\n");
    return 0;
}
