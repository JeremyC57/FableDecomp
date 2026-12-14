void __cdecl MixQuadsMMX_00c6aae0(const short*,unsigned long,long*,short,short);
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int LowSigned(unsigned x) {
    const int w = x & 65535u;
    return w < 32768 ? w : w - 65536;
}
static int MultiplyHigh(int a, int b) {
    const int p = a * b;
    return p >= 0 ? p / 65536 : -((-p + 65535) / 65536);
}
int main() {
    unsigned cases=0;
    const unsigned gains[] = {0, 1, 19, 32768, 65535};
    const int steps[] = {-32768, -511, -1, 0, 1, 511, 32767};
    unsigned random = 1987;
    for (unsigned channels = 1; channels <= 1; ++channels)
    for (unsigned g = 0; g < 5; ++g)
    for (unsigned s = 0; s < 7; ++s)
    for (unsigned ramp=1; ramp<2; ++ramp)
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
        int step=steps[s];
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
        MixQuadsMMX_00c6aae0(source+1,16,reinterpret_cast<long*>(live+1),static_cast<short>(gains[g]),static_cast<short>(step));
        ++cases;
        if (memcmp(source,saved,sizeof source) || memcmp(live,expected,sizeof live)) return 2;
    }
    printf("%u cases\n",cases); puts("00c6aae0_TEST PASS"); return 0;
}
