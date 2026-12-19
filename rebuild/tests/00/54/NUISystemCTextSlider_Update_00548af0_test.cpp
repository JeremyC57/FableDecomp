// Behaviour test for 00548af0 NUISystem::CTextSlider::Update (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct C { int st[3]; unsigned sel, prev; bool move; int base; void Base() { ++base; } void f() { Base(); if (move) { st[sel] = 3; st[prev] = 1; move = false; } } };
int main(void)
{
    C c; c.base = 0; c.st[0] = c.st[1] = c.st[2] = 0; c.sel = 2; c.prev = 0; c.move = true; c.f(); OK(c.base == 1 && c.st[2] == 3 && c.st[0] == 1 && !c.move); c.st[2] = 9; c.f(); OK(c.base == 2 && c.st[2] == 9);
    if (bad) { printf("00548af0_TEST FAIL\n"); return 1; }
    printf("00548af0_TEST PASS\n");
    return 0;
}
