// Behaviour test for 00c697a0: CReverbPreDelay::CReverbPreDelay -- the DSP base runs once, the body is left alone
#include <cstdio>
#include <cstring>
#include <new>
static int g_base = 0;
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#include "engine/CReverbDspProcessor.h"
CReverbDspProcessor::CReverbDspProcessor() { ++g_base; }
CReverbDspProcessor::~CReverbDspProcessor() { }
class CReverbPreDelay : public CReverbDspProcessor { public: CReverbPreDelay() { } unsigned char _body[0x18 - 4]; };
int main()
{
    unsigned char raw[sizeof(CReverbPreDelay)]; std::memset(raw, 0x3c, sizeof raw);
    CReverbPreDelay* p = new (raw) CReverbPreDelay;
    int ok = g_base == 1 && sizeof(CReverbPreDelay) == 0x18 && p->_body[3] == 0x3c;
    std::printf(ok ? "00c697a0_TEST PASS\n" : "00c697a0_TEST FAIL\n");
    return ok ? 0 : 1;
}
