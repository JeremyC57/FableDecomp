// Behaviour test of 0x00C71750: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CSalOpenALReverb { public: virtual void GetFrame(short* output); unsigned char m_raw[0x218]; int* m_pMixBuffer; };
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
int main()
{
    static CSalOpenALReverb reverb; static int mix[130]; static short out[130]; int i;
    for (i = 0; i < 130; ++i) { mix[i] = (i - 64) * 1000; out[i] = 0x5555; }
    mix[1] = 0x7fffffff; mix[2] = (int)0x80000000; mix[3] = 32767; mix[4] = 32768; mix[5] = -32768; mix[6] = -32769;
    reverb.m_pMixBuffer = mix;
    reverb.CSalOpenALReverb::GetFrame(out);
    for (i = 0; i < 128; ++i) CHECK(out[i] == (mix[i] > 32767 ? 32767 : mix[i] < -32768 ? -32768 : mix[i]));
    CHECK(out[128] == 0x5555 && out[129] == 0x5555);
    if (g_fail) return 1;
    printf("00c71750_TEST PASS\n");
    return 0;
}
