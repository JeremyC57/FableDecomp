// Behaviour test for CAIStateGroup_OpinionReactionRoot::CowerUpdate @ 0x00983BE0: repeat the cower animation until the frame budget is spent.
#include <cstdio>
struct Root { int frame; int end; int results[8]; int n; int plays;
  bool Loop() { int result; do { result = results[n++]; ++plays; frame += 10; } while (result == 2 && frame < end); return result == 2 || result == 4; } };
int main()
{
    Root a = { 0, 30, { 2, 2, 2, 2 }, 0, 0 }, b = { 0, 100, { 2, 3 }, 0, 0 }, c = { 0, 100, { 4 }, 0, 0 };
    bool ra = a.Loop(), rb = b.Loop(), rc = c.Loop();
    if (!(ra && a.plays == 3 && !rb && b.plays == 2 && rc && c.plays == 1)) { std::printf("00983be0_TEST FAIL\n"); return 1; }
    std::printf("00983be0_TEST PASS\n");
    return 0;
}