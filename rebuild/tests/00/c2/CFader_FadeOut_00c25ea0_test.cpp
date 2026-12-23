// CFader::FadeOut (0x00C25EA0); runs the row's own code: silent stays silent, a zero parameter goes silent at once, any other starts to fade out.
#include "../src/compiled/00/c2/CFader_FadeOut_00c25ea0.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00c25ea0_TEST FAIL: %s\n", #x); return 1; }
static CFader f, before;
static void set(long state, float value, bool angle)
{
    std::memset(&f, 0x11, sizeof(f));
    f.m_state = state; f.m_level = 0.7f; f.m_param.m_value = value; f.m_param.m_bAngle = angle;
    std::memcpy(&before, &f, sizeof(f));
}
static bool rest()      // nothing but the level and the state may change
{
    before.m_level = f.m_level; before.m_state = f.m_state;
    return std::memcmp(&before, &f, sizeof(f)) == 0;
}
int main()
{
    long s;
    for (s = 0; s < 4; ++s) {
        set(s, 0.0f, false); f.FadeOut(); CHECK(f.m_state == 2 && f.m_level == (s == 2 ? 0.7f : 0.0f) && rest());
        set(s, 0.3f, false); f.FadeOut(); CHECK(f.m_state == (s == 2 ? 2 : 0) && f.m_level == 0.7f && rest());
    }
    set(3, 6.28318531f, true); f.FadeOut(); CHECK(f.m_state == 2 && f.m_level == 0.0f && rest());      // a full turn is the angle zero
    set(3, -6.28318531f, true); f.FadeOut(); CHECK(f.m_state == 2 && f.m_level == 0.0f && rest());
    set(3, 6.28318531f, false); f.FadeOut(); CHECK(f.m_state == 0 && f.m_level == 0.7f && rest());     // but not for a plain value
    set(3, 1.0f, true); f.FadeOut(); CHECK(f.m_state == 0 && f.m_level == 0.7f && rest());
    std::printf("00c25ea0_TEST PASS\n");
    return 0;
}
