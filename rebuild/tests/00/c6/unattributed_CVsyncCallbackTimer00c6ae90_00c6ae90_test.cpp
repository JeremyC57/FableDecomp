// Behaviour test of 0x00C6AE90: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CFloatReverbDspEngine { public: virtual ~CFloatReverbDspEngine(); void Destroy(); };
class CFloatReverbEngine { public: ~CFloatReverbEngine(); unsigned char m_raw[0x52c]; };
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static int g_step = 0; static double g_block[0x530 / 8];
void CFloatReverbDspEngine::Destroy() { CHECK(++g_step == 1 && this == (void*)((unsigned char*)g_block + 0x28c)); }
CFloatReverbDspEngine::~CFloatReverbDspEngine() { CHECK(++g_step == 2 && this == (void*)((unsigned char*)g_block + 0x28c)); }
int main()
{
    ((CFloatReverbEngine*)g_block)->~CFloatReverbEngine();
    CHECK(g_step == 2);
    if (g_fail) return 1;
    printf("00c6ae90_TEST PASS\n");
    return 0;
}
