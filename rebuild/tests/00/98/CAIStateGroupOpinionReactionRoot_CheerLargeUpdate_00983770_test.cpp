// Behaviour test for CAIStateGroup_OpinionReactionRoot::CheerLargeUpdate @ 0x00983770: three animation steps, each after facing again.
#include <cstdio>
struct Root { int faceOk; int acts[3]; int faces; int steps;
  bool Face() { return faces++ < faceOk; } int Act() { return acts[steps++]; }
  bool Update() { if (!Face()) return false; int r = Act(); if (r != 2) return false; if (!Face()) return false; r = Act(); if (r != 2) return false;
                  if (!Face()) return false; return Act() == 2; } };
int main()
{
    Root a = { 3, { 2, 2, 2 }, 0, 0 }, b = { 3, { 2, 1, 2 }, 0, 0 }, c = { 2, { 2, 2, 2 }, 0, 0 };
    bool ra = a.Update(), rb = b.Update(), rc = c.Update();
    if (!(ra && a.steps == 3 && !rb && b.steps == 2 && !rc && c.steps == 2)) { std::printf("00983770_TEST FAIL\n"); return 1; }
    std::printf("00983770_TEST PASS\n");
    return 0;
}