#include <cstdio>
#include <cmath>
struct V { float x, y, z; };
static bool rule(V t, V c) { float dx = t.x - c.x, dy = t.y - c.y, dz = t.z - c.z; if ((float)std::sqrt(dx*dx + dy*dy + dz*dz) > 7.0f * 1.2f) return true; return false; }
int main()
{
    V o = { 0, 0, 0 }; V n = { 0.5f, 0.5f, 0.0f }; V f = { 30.0f, 0, 0 };
    bool want_near = false;
    if (!(rule(n, o) == want_near && rule(f, o) == !want_near)) { std::printf("00983ec0_TEST FAIL\n"); return 1; }
    std::printf("00983ec0_TEST PASS\n");
    return 0;
}