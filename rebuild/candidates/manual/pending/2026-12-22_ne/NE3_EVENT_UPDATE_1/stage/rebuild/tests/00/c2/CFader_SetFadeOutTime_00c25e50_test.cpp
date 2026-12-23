// CFader::SetFadeOutTime: step = period / time, or the whole range when the time is shorter than the period; nothing else changes.
#include "../src/compiled/00/c2/CFader_SetFadeOutTime_00c25e50.cpp"
#include <cstdio>
#include <cstring>
void CFader::SetValue(float, float) { }                 // 0x00C25FF0, only the constructor of the same file calls it
CFader::~CFader() { }                                   // 0x00C25E90, for the locals below
static bool Near(float a, float b) { float d = a - b; return d < 1e-5f && d > -1e-5f; }
#define CHECK(x) if (!(x)) { std::printf("00c25e50_TEST FAIL: %s\n", #x); return 1; }
int main()
{
    CFader f(1.0f), g(1.0f); std::memset(&f, 0, sizeof(f)); f.m_timeStep = 10.0f; std::memcpy(&g, &f, sizeof(f));
    f.SetFadeOutTime(250.0f); CHECK(Near(f.m_fadeOutStep, 0.04f));
    f.SetFadeOutTime(10.0f);  CHECK(Near(f.m_fadeOutStep, 1.0f));
    f.SetFadeOutTime(5.0f);   CHECK(f.m_fadeOutStep == 1.0f);
    f.SetFadeOutTime(40.0f);  CHECK(Near(f.m_fadeOutStep, 0.25f) && f.m_fadeInStep == 0.0f);
    CHECK(*reinterpret_cast<float*>(reinterpret_cast<char*>(&f) + 0x48) == f.m_fadeOutStep);
    f.m_fadeOutStep = 0.0f; CHECK(std::memcmp(&f, &g, sizeof(f)) == 0);
    std::printf("00c25e50_TEST PASS\n");
    return 0;
}
