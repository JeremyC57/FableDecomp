// Behaviour test for 0x00B16D50 NParticleEngine::CPSCOrbit::StartUpdate(params), linked with the row object.
#include <cstdio>
#include <cstring>
class C3DVector { public: float X, Y, Z; };
class CMatrix3x4 { public: float E[12]; };
static long g_words[0x180 / 4]; static char g_log[256]; static unsigned long g_seed; static char g_params; static bool g_ok = true; static float g_secs[8]; static int g_updates = 0;
namespace NParticleEngine {
template <class A, class B> class CParticleUpdateParameters;
typedef CParticleUpdateParameters<unsigned long, unsigned long> TParams;
class CPSCBase { public: C3DVector GetCurrentPositionLocal(const TParams& params, const unsigned long& param, float scale, bool flag, unsigned long index) const; };
class CPSCOrbit : public CPSCBase { public: virtual void StartUpdate(const TParams& params);                                            // the row
    class COrbitSettings; class COrbitState { public: void Initialise(const COrbitSettings& settings, unsigned long* seed); void Update(const COrbitSettings& settings, CMatrix3x4& transform, float secs); }; };
float __fastcall GetOneOverTickRate() { std::strcat(g_log, "T"); return 0.25f; }                                                            // stubs: 0x00AEAA00,
unsigned long& __fastcall GetRandomSeed() { return g_seed; }                                                                                  // 0x00AEAAD0,
C3DVector CPSCBase::GetCurrentPositionLocal(const TParams& params, const unsigned long& param, float scale, bool flag, unsigned long index) const   // 0x00AF2780,
{
    std::strcat(g_log, "P"); g_ok &= this == (void*)g_words && &params == (void*)&g_params && &param == (void*)&g_words[3] && scale == 1.0f && !flag && index == 0;
    C3DVector v; v.X = 2.0f; v.Y = 3.0f; v.Z = 5.0f; return v;
}
static int Index(const void* state, const void* settings) { int i = (int)((long*)state - &g_words[0xa0 / 4]) / 17; g_ok &= state == &g_words[0xa0 / 4 + 17 * i] && settings == &g_words[0x10 / 4 + 12 * i]; return i; }
void CPSCOrbit::COrbitState::Initialise(const COrbitSettings& settings, unsigned long* seed) { char t[4]; std::sprintf(t, "I%d", Index(this, &settings)); std::strcat(g_log, t); g_ok &= seed == &g_seed; }   // 0x00B161A0,
void CPSCOrbit::COrbitState::Update(const COrbitSettings& settings, CMatrix3x4& transform, float secs)                                    // 0x00B16410
{
    static const float want[12] = { 1, 0, 0, 0, 1, 0, 0, 0, 1, 2, 3, 5 }; int i = Index(this, &settings); char t[4]; std::sprintf(t, "%d", i); std::strcat(g_log, t);
    if (i == 0) { g_ok &= std::memcmp(transform.E, want, sizeof want) == 0; g_secs[g_updates++ & 7] = secs; } else g_ok &= transform.E[4] == (float)(6 + i) && secs == g_secs[(g_updates - 1) & 7];
    for (int k = 0; k < 12; ++k) transform.E[k] = (float)(7 + i);                                                                             // one matrix for the three states, made anew in each pass
}
}

int main()
{
    using namespace NParticleEngine; std::memset(g_words, 0x55, sizeof g_words); g_words[2] = 0x55555554; g_words[0x16c / 4] = 0;
    ((CPSCOrbit*)g_words)->CPSCOrbit::StartUpdate(*(const TParams*)&g_params);
    bool ok = std::strcmp(g_log, "TI0I1I2P012012012012") == 0 && g_updates == 4 && g_secs[0] == -0.25f && g_secs[1] == 0.0f && g_secs[2] == 0.25f && g_secs[3] == 0.5f;
    ok &= g_words[0x16c / 4] == 1 && *(float*)&g_words[0x170 / 4] == 0.75f && g_words[2] == 0x55555555 && g_words[3] == 0x55555555 && g_words[0x174 / 4] == 0x55555555;
    g_log[0] = 0; g_updates = 0; *(float*)&g_words[0x170 / 4] = 8.0f;
    ((CPSCOrbit*)g_words)->CPSCOrbit::StartUpdate(*(const TParams*)&g_params);
    ok &= std::strcmp(g_log, "TP012") == 0 && g_secs[0] == 8.0f && g_words[0x16c / 4] == 2 && *(float*)&g_words[0x170 / 4] == 8.25f && g_words[2] == 0x55555555;
    ok &= g_ok;
    std::printf(ok ? "00b16d50_TEST PASS\n" : "00b16d50_TEST FAIL\n");
    return ok ? 0 : 1;
}
