// Behaviour test for 00c69680: CDspGain::~CDspGain -- the base destructor runs after the (empty) body
#include <cstdio>
static int g_base = 0, g_body = 0;
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#include "engine/CReverbDspProcessor.h"
CReverbDspProcessor::CReverbDspProcessor() { }
CReverbDspProcessor::~CReverbDspProcessor() { ++g_base; }
class CDspGain : public CReverbDspProcessor { public: ~CDspGain() { ++g_body; } unsigned char _body[0x14 - 4]; };
int main()
{
    CReverbDspProcessor* p = new CDspGain;
    delete p;
    int ok = g_body == 1 && g_base == 1 && sizeof(CDspGain) == 0x14;
    std::printf(ok ? "00c69680_TEST PASS\n" : "00c69680_TEST FAIL\n");
    return ok ? 0 : 1;
}
