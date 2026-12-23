// FadeIn: from fading out (0) and silent (2) to fading in (1); fading in and full (3) stay; the level is not touched.
#include "../src/compiled/00/c2/CBankFileAsyncData_FreeBuffer_00c25e00.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00c25e00_TEST FAIL: %s\n", #x); return 1; }
int main()
{
    CFader f; std::memset(&f, 0, sizeof(f)); f.m_level = 0.5f;
    f.m_state = 0; f.FadeIn(); CHECK(f.m_state == 1);
    f.m_state = 2; f.FadeIn(); CHECK(f.m_state == 1);
    f.FadeIn(); CHECK(f.m_state == 1);
    f.m_state = 3; f.FadeIn(); CHECK(f.m_state == 3);
    CHECK(f.m_level == 0.5f);
    std::printf("OK_00c25e00\n");
    return 0;
}
