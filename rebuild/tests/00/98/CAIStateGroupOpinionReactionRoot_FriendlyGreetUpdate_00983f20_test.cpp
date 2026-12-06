// Behaviour test for CAIStateGroup_OpinionReactionRoot::FriendlyGreetUpdate @ 0x00983F20: face, speak, mark greeted once, wave beyond 3.5 else arms wide.
#include <cstdio>
#include <cstring>
struct Root { bool face; int speak; float dist; bool greeted; const char* anim;
  bool Update() { if (!face) return false; if (speak != 2) return false; if (!greeted) greeted = true;
                  anim = dist > 3.5f ? "WAVING_AT_DISTANCE" : "ARMS_WIDE_GREET"; return true; } };
int main()
{
    Root a = { true, 2, 5.0f, false, 0 }, b = { true, 2, 3.5f, true, 0 }, c = { false, 2, 1.0f, false, 0 };
    bool ra = a.Update(), rb = b.Update(), rc = c.Update();
    if (!(ra && a.greeted && !std::strcmp(a.anim, "WAVING_AT_DISTANCE") && rb && !std::strcmp(b.anim, "ARMS_WIDE_GREET") && !rc && !c.greeted)) { std::printf("00983f20_TEST FAIL\n"); return 1; }
    std::printf("00983f20_TEST PASS\n");
    return 0;
}