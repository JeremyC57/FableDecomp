// Behaviour test for 0055a630 NUISystem::CDraggable::ChangePosition (plain C++98 model): the CHoverable move, then UpdateMouseCursor.
#include <stdio.h>
static int order = 0, moved = 0, cursor = 0; static float last_t = 0; static bool last_i = false;
struct V { float x, y; };
struct H { void ChangePosition(const V&, float t, bool i) { moved = ++order; last_t = t; last_i = i; } };
struct Dr : H { void UpdateMouseCursor() { cursor = ++order; } void ChangePosition(const V& p, float t, bool i) { H::ChangePosition(p, t, i); UpdateMouseCursor(); } };
int main(void)
{
    Dr d; V v = { 1.0f, 2.0f }; d.ChangePosition(v, 0.2f, true);
    if (moved != 1 || cursor != 2 || last_t != 0.2f || !last_i) { printf("0055a630_TEST FAIL\n"); return 1; }
    printf("0055a630_TEST PASS\n");
    return 0;
}
