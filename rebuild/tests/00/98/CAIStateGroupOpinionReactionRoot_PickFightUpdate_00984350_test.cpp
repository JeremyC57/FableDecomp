#include <cstdio>
struct Root { bool face; int speak; int act; int calls;
  bool TurnToFace() { ++calls; return face; } int Wait() { ++calls; return speak; } int Act() { ++calls; return act; }
  bool Update() { if (!TurnToFace()) return false; bool in_progress; { in_progress = Wait() != 2; } if (in_progress) return false; { return Act() == 2; } } };
static bool run(bool f, int s, int x, int* calls) { Root r = { f, s, x, 0 }; bool b = r.Update(); *calls = r.calls; return b; }
int main()
{
    int c1, c2, c3, c4;
    bool a = run(false, 2, 2, &c1), b = run(true, 1, 2, &c2), d = run(true, 2, 1, &c3), e = run(true, 2, 2, &c4);
    if (!(!a && c1 == 1 && !b && c2 == 2 && !d && c3 == 3 && e && c4 == 3)) { std::printf("00984350_TEST FAIL\n"); return 1; }
    std::printf("00984350_TEST PASS\n");
    return 0;
}