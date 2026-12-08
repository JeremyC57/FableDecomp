// Behaviour test for 0x009856c0 CAIStateGroup_OpinionReactionRoot::HeroTitle*IsRunnable: hero with a titled tag > 0, farther than 3 units,
// and (player thing, type 2) an attitude other than disdain (3), offensive (8) or fear (4).
#include <cstdio>
#include <cmath>
struct Thing { bool hero; int title; long tag; float x, y, z; int type; };
static bool Runnable(const Thing& t, const Thing& self, int attitude)
{
    if (t.hero && t.title != 0 && t.tag > 0) {
        float dx = t.x - self.x, dy = t.y - self.y, dz = t.z - self.z;
        if (std::sqrt(dx * dx + dy * dy + dz * dz) > 3.0f) {
            if (t.type == 2)
                return attitude != 3 && attitude != 8 && attitude != 4;
            return true;
        }
    }
    return false;
}
int main()
{
    Thing self = { false, 0, 0, 0, 0, 0, 1 };
    Thing a = { true, 5, 7, 10, 0, 0, 1 };
    int fail = 0;
    fail |= !Runnable(a, self, 3);
    a.type = 2; fail |= Runnable(a, self, 3) || Runnable(a, self, 8) || Runnable(a, self, 4) || !Runnable(a, self, 1);
    a.x = 2; fail |= Runnable(a, self, 1);
    a.x = 10; a.title = 0; fail |= Runnable(a, self, 1);
    a.title = 1; a.tag = 0; fail |= Runnable(a, self, 1);
    a.tag = 1; a.hero = false; fail |= Runnable(a, self, 1);
    if (fail) { std::printf("009856c0_TEST FAIL\n"); return 1; }
    std::printf("009856c0_TEST PASS\n");
    return 0;
}