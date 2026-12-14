#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
#define FABLE_RETAIL_CODA_HOST_ALLOCATION_PASS23
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "rebuild_abi.h"
#include "engine/CSalOpenALReverb.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifndef FABLE_TEST_WITH_CODA
extern "C" inline void FABLE_CDECL CodaFree(void*) { abort(); }
#endif
CSalReverb::~CSalReverb() {}
CSalBaseReverb::~CSalBaseReverb() {}
int CSalReverb::Create(CSalPlatform*) { abort(); }
void CSalReverb::Release() { abort(); }
bool CSalReverb::IsSoftware() const { abort(); }
void CSalReverb::AddSwInput(const int*) { abort(); }
void CSalBaseReverb::GetFrame(short*) { abort(); }
struct ChannelReverb : CSalBaseReverb {
    void Update(const CCodaEnvironment*) { abort(); }
    void Process() { abort(); }
    void Set(int* data) { m_pMixBuffer = data; m_bInputValid = false; }
    bool Valid() const { return m_bInputValid; }
};

static int LowSigned(unsigned x) {
    const int w = x & 65535u;
    return w < 32768 ? w : w - 65536;
}
static int MultiplyHigh(int a, int b) {
    const int p = a * b;
    return p >= 0 ? p / 65536 : -((-p + 65535) / 65536);
}
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00c6ad10.cpp"
#endif
#ifdef TEST_INTEGRATED
void runVoiceMix(CSalBaseReverb*,const short*,unsigned int,unsigned short,unsigned short,bool);
#endif
int main() {
    unsigned cases=0;
    const unsigned gains[] = {0, 1, 19, 32768, 65535};
    const int steps[] = {-32768, -511, -1, 0, 1, 511, 32767};
    unsigned random = 1987;
    for (unsigned channels = 1; channels <= 6; ++channels)
    for (unsigned g = 0; g < 5; ++g)
    for (unsigned s = 0; s < 7; ++s)
    #ifdef TEST_INTEGRATED
    for (unsigned ramp = 0; ramp < 2; ++ramp)
#else
    for (unsigned ramp = 1; ramp < 2; ++ramp)
#endif
    {
        int live[130]; unsigned expected[130]; short source[6*128+2], saved[6*128+2];
        for (unsigned i = 0; i < 130; ++i) {
            random = 1664525u * random + 1013904223u; expected[i] = random;
        }
        memcpy(live, expected, sizeof live);
        for (unsigned i = 0; i < 6*128+2; ++i) {
            random = 1664525u * random + 1013904223u; source[i] = static_cast<short>(LowSigned(random >> 13));
        }
        memcpy(saved, source, sizeof source);
        const unsigned channelGain = gains[g] / channels;
#ifdef TEST_INTEGRATED
        unsigned short newGain = static_cast<unsigned short>(32768+steps[s]);
        int step=(int(newGain)-int(gains[g]))/128;
#else
        int step=steps[s];
#endif
        const int delta = ramp ? LowSigned(static_cast<unsigned>(step) / channels) : 0;
        for (unsigned ch = 0; ch < channels; ++ch) {
            int gain[4];
            for (unsigned i = 0; i < 4; ++i) gain[i] = LowSigned(channelGain + delta * i);
            for (unsigned i = 0; i < 128; ++i) {
                const unsigned lane = i % 4;
                expected[i+1] += 2 * MultiplyHigh(source[ch*128+i+1],gain[lane]);
                const int next = gain[lane] + LowSigned(delta*4);
                gain[lane] = next < -32768 ? -32768 : next > 32767 ? 32767 : next;
            }
        }
        ChannelReverb reverb;
        reverb.Set(live+1);
#ifdef TEST_INTEGRATED
        runVoiceMix(&reverb,source+1,channels,static_cast<unsigned short>(gains[g]),newGain,ramp!=0);
#else
        reverb.MixSourceDiscreteMultichannelFade(source+1,channels,static_cast<unsigned short>(gains[g]),static_cast<short>(steps[s]));
#endif
        if (reverb.Valid() != (ramp != 0 || channelGain != 0)) return 1;
        ++cases;
        if (memcmp(source,saved,sizeof source) || memcmp(live,expected,sizeof live)) return 2;
    }
    printf("%u cases\n",cases); puts("00c6ad10_TEST PASS"); return 0;
}
