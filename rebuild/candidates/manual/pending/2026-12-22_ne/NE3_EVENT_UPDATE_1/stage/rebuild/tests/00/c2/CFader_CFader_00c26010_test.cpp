// The constructor: silent, level 0, value 0 at once, tail wait time and both fade times 250.
#include "../src/compiled/00/c2/CFader_CFader_00c26010.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00c26010_TEST FAIL: %s\n", #x); return 1; }
static int calls; static float value = -1.0f, valueTime = -1.0f; static CFader* who;
void CFader::SetValue(float v, float t) { ++calls; value = v; valueTime = t; who = this; }
CFader::~CFader() { }
static bool Near(float a, float b) { return a - b < 1e-6f && b - a < 1e-6f; }
int main()
{
    CFader f(10.0f);
    CHECK(calls == 1 && who == &f && value == 0.0f && valueTime == 0.0f);
    CHECK(f.m_timeStep == 10.0f && f.m_level == 0.0f && f.m_silentTime == 0.0f && f.m_state == 2 && !f.m_param.m_bAngle);
    CHECK(f.m_tailWaitTime == 250.0f && Near(f.m_fadeInStep, 0.04f) && Near(f.m_fadeOutStep, 0.04f));
    CFader slow(500.0f);   // a step longer than the fade time: one step does it
    CHECK(slow.m_fadeInStep == 1.0f && slow.m_fadeOutStep == 1.0f);
    std::printf("00c26010_TEST PASS\n");
    return 0;
}
