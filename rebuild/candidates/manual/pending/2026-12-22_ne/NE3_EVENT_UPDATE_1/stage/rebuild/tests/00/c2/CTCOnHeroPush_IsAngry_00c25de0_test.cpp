// IsTailOver: silent time against tail wait time, equal counts as over; the fader is not changed.
#include "../src/compiled/00/c2/CTCOnHeroPush_IsAngry_00c25de0.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00c25de0_TEST FAIL: %s\n", #x); return 1; }
int main()
{
    CFader f; std::memset(&f, 0, sizeof(f));
    f.m_tailWaitTime = 250.0f;
    f.m_silentTime = 249.0f; CHECK(!f.IsTailOver());
    f.m_silentTime = 250.0f; CHECK(f.IsTailOver());
    f.m_silentTime = 300.0f; CHECK(f.IsTailOver());
    f.m_tailWaitTime = 301.0f; CHECK(!f.IsTailOver());
    CHECK(f.m_silentTime == 300.0f && f.m_state == 0);
    std::printf("OK_00c25de0\n");
    return 0;
}
