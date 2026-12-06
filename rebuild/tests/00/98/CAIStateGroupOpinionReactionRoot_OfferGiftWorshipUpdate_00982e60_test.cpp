#include <cstdio>
struct Root { bool face; int speak; int calls;
  bool TurnToFace() { ++calls; return face; } int Wait() { ++calls; return speak; }
  bool Update() { if (!TurnToFace()) return false; bool in_progress; { in_progress = Wait() != 2; } if (in_progress) return false; return true; } };
static bool run(bool f, int s, int* calls) { Root r = { f, s, 0 }; bool b = r.Update(); *calls = r.calls; return b; }
int main()
{
    int c1, c2, c3;
    bool a = run(false, 2, &c1), b = run(true, 2, &c2), d = run(true, 1, &c3);
    if (!(!a && c1 == 1 && b && c2 == 2 && !d && c3 == 2)) { std::printf("00982e60_TEST FAIL\n"); return 1; }
    std::printf("00982e60_TEST PASS\n");
    return 0;
}