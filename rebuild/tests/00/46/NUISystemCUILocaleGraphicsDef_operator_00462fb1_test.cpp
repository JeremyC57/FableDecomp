// Behaviour test for 00462fb1 NUISystem::CUILocaleGraphicsDef::operator= (plain C++98 model: base part, then the members in order; returns this).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct D { int base; int map; int vec[3]; int ring; }; static D* f(D* a, const D* b) { *a = *b; return a; }
int main(void)
{
    D x = {0,0,{0,0,0},0}; D y = {1,2,{3,4,5},6}; OK(f(&x, &y) == &x); OK(x.base == 1 && x.map == 2 && x.vec[2] == 5 && x.ring == 6);
    if (bad) { printf("00462fb1_TEST FAIL\n"); return 1; }
    printf("00462fb1_TEST PASS\n");
    return 0;
}
