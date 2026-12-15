#include <cstdio>
#include <cstdlib>
#include <cstring>
struct CRGBFloatColour { float m_r, m_g, m_b, m_a; };
class CEnvironmentSpellEffectInterface { public: unsigned char _pad[0x54]; CRGBFloatColour m_monochromeColour; unsigned char _pad64[0x70]; CRGBFloatColour m_previousMonochromeColour;
    void SetDisplacementMonochromeEffectColour(const CRGBFloatColour& colour, bool keepPrevious) { m_monochromeColour = colour; if (!keepPrevious) m_previousMonochromeColour = colour; } };
int main() {
    CEnvironmentSpellEffectInterface e; std::memset(&e, 0, sizeof e); CRGBFloatColour c = { 1.0f, 0.5f, 0.25f, 1.0f }; e.SetDisplacementMonochromeEffectColour(c, false);
    if (e.m_monochromeColour.m_g != 0.5f || e.m_previousMonochromeColour.m_b != 0.25f) { std::printf("00884f90_TEST FAIL\n"); return 1; }
    CRGBFloatColour d = { 0.0f, 0.0f, 0.0f, 0.5f }; e.SetDisplacementMonochromeEffectColour(d, true); if (e.m_monochromeColour.m_a != 0.5f || e.m_monochromeColour.m_r != 0.0f || e.m_previousMonochromeColour.m_r != 1.0f) { std::printf("00884f90_TEST FAIL\n"); return 1; }
    std::printf("00884f90_TEST PASS\n"); return 0;
}