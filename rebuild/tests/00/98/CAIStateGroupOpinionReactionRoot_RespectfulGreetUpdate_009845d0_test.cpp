// Behaviour test for CAIStateGroup_OpinionReactionRoot::RespectfulGreetUpdate @ 0x009845D0: face, speak, mark greeted once, animate.
#include <cstdio>
struct Root { bool face; int speak; int act; int calls; bool greeted; int marks;
  bool TurnToFace() { ++calls; return face; } int Wait() { ++calls; return speak; } int Act() { ++calls; return act; }
  bool Greeted() { return greeted; } void SetGreeted() { greeted = true; ++marks; }
  bool Update() { if (!TurnToFace()) return false; bool in_progress; { in_progress = Wait() != 2; } if (in_progress) return false;
                  if (!Greeted()) SetGreeted(); { return Act() == 2; } } };
int main()
{
    Root a = { false, 2, 2, 0, false, 0 }, b = { true, 1, 2, 0, false, 0 }, c = { true, 2, 2, 0, false, 0 }, d = { true, 2, 1, 0, true, 0 };
    bool ra = a.Update(), rb = b.Update(), rc = c.Update(), rd = d.Update();
    if (!(!ra && a.calls == 1 && !rb && b.marks == 0 && rc && c.marks == 1 && c.greeted && !rd && d.marks == 0)) { std::printf("009845d0_TEST FAIL\n"); return 1; }
    std::printf("009845d0_TEST PASS\n");
    return 0;
}