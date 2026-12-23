// Behaviour test of 0x00C6B050: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CReverbConstants; class CFloatReverbConstants; class CHLRvbParams; class CFloatReverbParameters;
class CReverbConstants { public: unsigned int m_raw[7]; };                       // table, outputs, rate, four sizes
class CFloatReverbParameterTranslator { public: void Create(CFloatReverbConstants*); void Translate(CFloatReverbParameters*, CHLRvbParams*); };
class CFloatReverbDspEngine { public: bool Create(CFloatReverbConstants*); };
class CHLRvbParams { public: void SetDefaults(); };
class CFloatReverbEngine { public: bool Create(CReverbConstants* p); unsigned int m_raw[0x52c / 4]; };
class Engine { public: virtual ~Engine() { } virtual void Commit(void* p, bool b); };   // slot 1 of the class table at +0x28C
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static CFloatReverbEngine g_engine; static int g_step = 0; static bool g_result = true; static void* g_params = 0; static float g_decay = 0;
void CFloatReverbParameterTranslator::Create(CFloatReverbConstants* c) { CHECK(++g_step == 1 && this == (void*)&g_engine.m_raw[0x260 / 4] && c == (void*)&g_engine.m_raw[0x234 / 4]); }
bool CFloatReverbDspEngine::Create(CFloatReverbConstants* c) { CHECK(++g_step == 2 && this == (void*)&g_engine.m_raw[0x28c / 4] && c == (void*)&g_engine.m_raw[0x234 / 4]); return g_result; }
void CHLRvbParams::SetDefaults() { CHECK(++g_step == 3); g_params = this; ((float*)this)[4] = g_decay; }
void CFloatReverbParameterTranslator::Translate(CFloatReverbParameters* p, CHLRvbParams* h) { CHECK(++g_step == 4 && p == (void*)g_engine.m_raw && h == g_params); }
void Engine::Commit(void* p, bool b) { CHECK(++g_step == 5 && this == (void*)&g_engine.m_raw[0x28c / 4] && p == (void*)g_engine.m_raw && b); }
int main()
{
    static Engine model; int i;
    memcpy(&g_engine.m_raw[0x28c / 4], &model, 4);
    CReverbConstants c = { { 0x11111111, 2, 48000, 0, 0, 0, 0 } };
    g_decay = 3.2f;
    CHECK(g_engine.Create(&c) && g_step == 5);
    static const unsigned int sizes[4] = { 25939, 4800, 48000, 24000 };         // from the rate, as the caller gave none
    static const unsigned int shorts[4] = { 2335, 2784, 3374, 4091 };
    for (i = 0; i < 4; ++i) CHECK(c.m_raw[3 + i] == sizes[i] && g_engine.m_raw[(0x250 + 4 * i) / 4] == shorts[i]);
    CHECK(memcmp(&g_engine.m_raw[0x234 / 4], c.m_raw, 28) == 0 && g_engine.m_raw[0x524 / 4] == 3 * 48000);
    CReverbConstants own = { { 0x11111111, 4, 44100, 5, 6, 7, 8 } };
    g_step = 0; g_result = false;
    CHECK(!g_engine.Create(&own) && g_step == 5);
    for (i = 0; i < 4; ++i) CHECK(own.m_raw[3 + i] == (unsigned int)(5 + i));   // given sizes stay
    if (g_fail) return 1;
    printf("00c6b050_TEST PASS\n");
    return 0;
}
