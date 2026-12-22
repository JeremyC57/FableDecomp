// Behaviour test for 00c6a280: CReverbTapBank::CReverbTapBank -- base, then four taps (each: base, gain, tap)
#include <cstdio>
#include <cstring>
static char g_seq[64] = "";
static void Log(const char* s) { std::strcat(g_seq, s); }
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#include "engine/CReverbDspProcessor.h"
CReverbDspProcessor::CReverbDspProcessor() { Log("o"); }
CReverbDspProcessor::~CReverbDspProcessor() { Log("~o"); }
class CDspGain : public CReverbDspProcessor { public: CDspGain() { Log("g"); } ~CDspGain() { Log("~g"); } float m_gain[4]; };
class CReverbFilterTap : public CReverbDspProcessor {
public:
    CReverbFilterTap() { Log("T"); }
    CDspGain m_gain; float* m_data; unsigned int m_size; unsigned int m_pos; unsigned int m_index;
};
class CReverbDiffuserStage : public CReverbDspProcessor {
public:
    CReverbDiffuserStage() { Log("S"); }
    float* m_data; unsigned int m_size; unsigned int m_pos; CDspGain m_gain; unsigned int m_index;
};
class CReverbTapBank : public CReverbDspProcessor {
public:
    CReverbTapBank() { Log("B"); }
    CReverbFilterTap m_taps[4]; unsigned int m_channels; unsigned int m_firstIndex; unsigned int m_endIndex;
};
struct CReverbConfig;
class CReverbDiffuser : public CReverbDspProcessor {
public:
    CReverbDiffuser() : m_pConfig(0) { Log("D"); }
    CDspGain m_gains[3]; CReverbDiffuserStage m_stages[2]; CReverbConfig* m_pConfig; unsigned int m_firstIndex; unsigned int m_endIndex;
};
int main()
{
    CReverbTapBank* b = new CReverbTapBank;
    int ok = std::strcmp(g_seq, "ooogToogToogToogTB") == 0 && sizeof(CReverbTapBank) == 0xb0 && sizeof(CReverbFilterTap) == 0x28
          && (char*)&b->m_taps[0] - (char*)b == 4 && (char*)&b->m_channels - (char*)b == 0xa4;
    delete b;
    std::printf(ok ? "00c6a280_TEST PASS\n" : "00c6a280_TEST FAIL\n");
    return ok ? 0 : 1;
}
