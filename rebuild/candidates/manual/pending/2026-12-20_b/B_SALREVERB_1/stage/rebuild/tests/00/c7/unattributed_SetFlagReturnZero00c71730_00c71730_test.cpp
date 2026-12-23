// Behaviour test of 0x00C71730: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CSalPlatform;
class CSalOpenALReverb { public: virtual int Create(CSalPlatform* pPlatform); unsigned char m_raw[0x21c]; };
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
int main()
{
    static CSalOpenALReverb reverb;
    memset(reverb.m_raw, 0xAB, sizeof(reverb.m_raw));
    CHECK(reverb.CSalOpenALReverb::Create(0) == 0 && reverb.m_raw[0] == 1);                   // m_bActive at +4
    for (int i = 1; i < 0x21c; ++i) CHECK(reverb.m_raw[i] == 0xAB);
    if (g_fail) return 1;
    printf("00c71730_TEST PASS\n");
    return 0;
}
