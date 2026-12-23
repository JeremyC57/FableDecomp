// UpdateReverb: fader and playbacks every time; new parameters only when they changed and the tail is over, then the flag is cleared and the fader fades in.
#include "../src/compiled/00/c1/CVBordelloScript_HeroWorksInBrothel_00c12040.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00c12040_TEST FAIL: %s\n", #x); return 1; }
static double room[sizeof(CSoundEventManager) / 8 + 1]; static CSoundEventManager* const manager = reinterpret_cast<CSoundEventManager*>(room);
static char steps[16]; static int n; static bool over; static const void* given; static void* target; static int wrong;
static void Step(char c) { steps[n++] = c; steps[n] = 0; }
static void Fader(CFader* f, char c) { if (f != &manager->m_fader) ++wrong; Step(c); }
void CFader::Update() { Fader(this, 'u'); }
bool CFader::IsTailOver() { Fader(this, 't'); return over; }
void CFader::FadeIn() { Fader(this, 'f'); if (manager->ReverbParametersChanged) ++wrong; }
void CSoundEventManager::UpdatePlaybackReverbLevels() { if (this != manager) ++wrong; Step('p'); }
void CAudioResources::SetReverbParameters(const LHA::CReverbParameters& p) { target = this; given = &p; Step('s'); if (!manager->ReverbParametersChanged) ++wrong; }
static bool Run(const char* expected) { n = 0; steps[0] = 0; manager->UpdateReverb(); return std::strcmp(steps, expected) == 0; }
int main()
{
    static double other[4]; manager->Resources = reinterpret_cast<CAudioResources*>(other);
    over = true; CHECK(Run("up"));
    manager->ReverbParametersChanged = true; over = false; CHECK(Run("upt") && manager->ReverbParametersChanged);
    over = true; CHECK(Run("uptsf") && !manager->ReverbParametersChanged);
    CHECK(target == other && given == reinterpret_cast<char*>(room) + 0x82c && wrong == 0);
    CHECK(Run("up"));
    std::printf("00c12040_TEST PASS\n");
    return 0;
}
