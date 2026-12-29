// Behaviour test for 0x00B161A0 NParticleEngine::CPSCOrbit::COrbitState::Initialise(settings, seed), linked with the row object.
#include <cstdio>
#include <cstring>
class C3DVector { public: float X, Y, Z; };
namespace NParticleEngine { class CPSCOrbit { public:
    class COrbitSettings { public: long Type; bool Enabled; float Radius, Expand; bool CycleFlag;
        float CycleTime, SqueezeScale, SqueezeAngle, RotateSpeed, RotateStart, RotateSpeedRandom, RotateStartRandom; };
    class COrbitState { public: float NextAngle, RotateSpeedRandomValue; C3DVector FromPosition, ToPosition, NextPosition, FromTangent, ToTangent;
        void Initialise(const COrbitSettings& settings, unsigned long* seed); };                                     // the row
}; }
static bool g_ok = true;
float __fastcall GFFloatRandom(float range, unsigned long* seed) { g_ok &= range == 2.0f; return ++*seed == 1 ? 1.5f : 0.5f; }   // stub

int main()
{
    NParticleEngine::CPSCOrbit::COrbitSettings s; NParticleEngine::CPSCOrbit::COrbitState o; unsigned long seed = 0; int i;
    memset(&s, 0x41, sizeof(s)); s.RotateSpeed = 3.0f; s.RotateStart = 10.0f; s.RotateSpeedRandom = 2.0f; s.RotateStartRandom = 4.0f;
    float* f = (float*)&o; for (i = 0; i < 17; ++i) f[i] = 7.0f;
    o.Initialise(s, &seed);
    // the start 10 + 0.5 * 4 = 12, the random part of the speed -0.5 * 2 = -1, then two steps back: 12 - (3 - 1) * 2 = 8
    bool ok = g_ok && seed == 2 && o.RotateSpeedRandomValue == -1.0f && o.NextAngle == 8.0f;
    for (i = 2; i < 17; ++i) ok &= f[i] == (i >= 5 && i < 11 ? 0.0f : 7.0f);
    std::printf(ok ? "00b161a0_TEST PASS\n" : "00b161a0_TEST FAIL\n");
    return ok ? 0 : 1;
}
