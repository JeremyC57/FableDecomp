// Behaviour test of 0x00C547A0: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CSalPlatform { public: unsigned char m_raw[0x1d8]; };
class CSalSwReverb {
public:
    virtual ~CSalSwReverb() { }
    virtual int Create(CSalPlatform* pPlatform);
    unsigned char m_raw[0x820];                          // from +4
private:
    bool Initialize();
};
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static bool g_result = true; static int g_calls = 0;
bool CSalSwReverb::Initialize() { ++g_calls; CHECK(m_raw[0] == 0 && *(void**)&m_raw[0x21c] == (void*)&g_calls); return g_result; }
int main()
{
    static CSalPlatform platform; static CSalSwReverb reverb;
    memset(reverb.m_raw, 0xAB, sizeof(reverb.m_raw));
    *(void**)&platform.m_raw[0x58] = &g_calls;                                  // m_pMixer
    CHECK(reverb.CSalSwReverb::Create(&platform) == 0 && g_calls == 1);
    g_result = false;
    CHECK(reverb.CSalSwReverb::Create(&platform) == -9 && g_calls == 2);
    for (int i = 1; i < 0x820; ++i) CHECK((i >= 0x21c && i < 0x220) || reverb.m_raw[i] == 0xAB);
    if (g_fail) return 1;
    printf("00c547a0_TEST PASS\n");
    return 0;
}
