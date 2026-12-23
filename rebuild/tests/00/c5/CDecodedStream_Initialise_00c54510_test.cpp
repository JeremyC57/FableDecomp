// Behaviour test of 0x00C54510: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
struct _RVB_VECTOR { float x, y, z; };
struct _CENVIRONMENT { int m_words[27]; };
extern const _RVB_VECTOR g_zeroVector_012b89e8; const _RVB_VECTOR g_zeroVector_012b89e8 = { 0.0f, 0.0f, 0.0f };
extern const _CENVIRONMENT g_defaultSourceProperties_012b89f8;
const _CENVIRONMENT g_defaultSourceProperties_012b89f8 = { { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27 } };
class CReverbConstants;
class CHLRvbParams { public:
    void SetDecayTime(float v);
    void SetDecayLFRatio(float v);
    void SetDecayHFRatio(float v);
    void SetLFReference(float v);
    void SetHFReference(float v);
    void SetReflectionsGain(float v);
    void SetReflectionsDelay(float v);
    void SetReverbGain(float v);
    void SetReverbDelay(float v);
    void SetDiffusion(float v);
    void SetDensity(float v);
    void SetEchoTime(float v);
    void SetEchoDepth(float v);
    void SetModulationTime(float v);
    void SetModulationDepth(float v);
    void SetSize(float v);
};
class CFloatReverbEngine { public: bool Create(CReverbConstants* p); void Commit(CHLRvbParams* p, bool bInitialise); };
class CSalSwReverb {
public:
    unsigned char m_raw[0x824];
private:
    bool Initialize();
    friend int main();
};
extern "C" void __cdecl CodaFree(void*) { }
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static void* g_params = 0; static int g_ids[40]; static float g_values[40]; static int g_n = 0;
static void Hit(void* self, int id, float value) { g_params = self; if (g_n < 40) { g_ids[g_n] = id; g_values[g_n] = value; } ++g_n; }
void CHLRvbParams::SetDecayTime(float v) { Hit(this, 0x10, v); }
void CHLRvbParams::SetDecayLFRatio(float v) { Hit(this, 0x14, v); }
void CHLRvbParams::SetDecayHFRatio(float v) { Hit(this, 0x18, v); }
void CHLRvbParams::SetLFReference(float v) { Hit(this, 0x1c, v); }
void CHLRvbParams::SetHFReference(float v) { Hit(this, 0x20, v); }
void CHLRvbParams::SetReflectionsGain(float v) { Hit(this, 0x24, v); }
void CHLRvbParams::SetReflectionsDelay(float v) { Hit(this, 0x28, v); }
void CHLRvbParams::SetReverbGain(float v) { Hit(this, 0x2c, v); }
void CHLRvbParams::SetReverbDelay(float v) { Hit(this, 0x30, v); }
void CHLRvbParams::SetDiffusion(float v) { Hit(this, 0x34, v); }
void CHLRvbParams::SetDensity(float v) { Hit(this, 0x38, v); }
void CHLRvbParams::SetEchoTime(float v) { Hit(this, 0x3c, v); }
void CHLRvbParams::SetEchoDepth(float v) { Hit(this, 0x40, v); }
void CHLRvbParams::SetModulationTime(float v) { Hit(this, 0x44, v); }
void CHLRvbParams::SetModulationDepth(float v) { Hit(this, 0x48, v); }
void CHLRvbParams::SetSize(float v) { Hit(this, 0x64, v); }
static CSalSwReverb g_reverb; static bool g_created = false; static int g_commits = 0;
bool CFloatReverbEngine::Create(CReverbConstants* p)
{
    unsigned int* w = (unsigned int*)p;                                         // m_uiNumOutputs +4, m_uiSamplesPerSecond +8, four sizes
    CHECK(this == (void*)&g_reverb.m_raw[0x2f8] && w[1] == 4 && w[2] == 44100 && w[3] == 0 && w[4] == 0 && w[5] == 0 && w[6] == 0);
    return g_created;
}
void CFloatReverbEngine::Commit(CHLRvbParams* p, bool bInitialise) { CHECK(p == g_params && bInitialise && g_n == 16); ++g_commits; }
int main()
{
    unsigned char* raw = g_reverb.m_raw; int i;
    memset(raw, 0xAB, 0x824);
    CHECK(!g_reverb.Initialize() && g_n == 0 && g_commits == 0);
    for (i = 0; i < 0x824; ++i) CHECK(raw[i] == 0xAB);                          // no engine: nothing is written
    g_created = true; *(unsigned int*)&raw[0x290] = 1;
    CHECK(g_reverb.Initialize() && g_commits == 1 && g_params == (void*)&raw[0x290]);
    CHECK(memcmp(&raw[0x224], &g_defaultSourceProperties_012b89f8, 0x6c) == 0);
    CHECK(*(unsigned int*)&raw[0x290] == (1 | 0x20 | 0x40 | 0x80 | 0x800 | 0x4000));
    CHECK(*(int*)&raw[0x294] == -10000 && *(int*)&raw[0x298] == 0 && *(int*)&raw[0x29c] == 0);
    for (i = 0x2dc; i < 0x2f4; ++i) CHECK(raw[i] == 0);                         // both pans
    static const int ids[16] = { 0x10, 0x18, 0x14, 0x24, 0x28, 0x2c, 0x30, 0x64, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x1c, 0x20 };
    static const float values[16] = { 1.0f, 0.5f, 1.0f, 0.0f, 0.02f, 0.0f, 0.04f, 7.5f, 1.0f, 1.0f, 0.075f, 0.0f, 0.04f, 0.0f, 200.0f, 5000.0f };
    for (i = 0; i < 16; ++i) CHECK(g_ids[i] == ids[i] && g_values[i] == values[i]);
    if (g_fail) return 1;
    printf("00c54510_TEST PASS\n");
    return 0;
}
