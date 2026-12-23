// Behaviour test of 0x00C6AFC0: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CFloatReverbParameterTranslator { public: CFloatReverbParameterTranslator(); unsigned char m_raw[0x2c]; };
class CFloatReverbDspEngine { public: CFloatReverbDspEngine(); unsigned char m_raw[0x298]; };
class CFloatReverbEngine { public: CFloatReverbEngine(); unsigned char m_raw[0x52c]; };
inline void* operator new(unsigned int, void* p) { return p; }
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static int g_step = 0; static void* g_translator = 0; static void* g_engine = 0;
CFloatReverbParameterTranslator::CFloatReverbParameterTranslator() { g_translator = this; CHECK(++g_step == 1); }
CFloatReverbDspEngine::CFloatReverbDspEngine() { g_engine = this; CHECK(++g_step == 2); }
int main()
{
    static unsigned int block[0x52c / 4]; int i;
    memset(block, 0xAB, sizeof(block));
    CHECK(::new (block) CFloatReverbEngine == (void*)block && g_step == 2);
    CHECK(g_translator == &block[0x260 / 4] && g_engine == &block[0x28c / 4]);
    unsigned int* constants = &block[0x234 / 4];
    CHECK(constants[0] != 0xABABABABu && constants[1] == 2 && constants[2] == 48000);
    for (i = 3; i < 7; ++i) CHECK(constants[i] == 0);
    for (i = 7; i < 11; ++i) CHECK(constants[i] == 0xABABABABu);                // the short reverb lengths are not set
    for (i = 0; i < 0x234 / 4; ++i) CHECK(block[i] == 0xABABABABu);             // neither are the parameters
    CHECK(block[0x524 / 4] == 0 && block[0x528 / 4] == 0);
    if (g_fail) return 1;
    printf("00c6afc0_TEST PASS\n");
    return 0;
}
