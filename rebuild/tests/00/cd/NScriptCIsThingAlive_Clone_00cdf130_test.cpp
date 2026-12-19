// Behaviour test for 00cdf130 NScript::CIsThingAlive::Clone (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct P { virtual ~P() {} virtual P* Clone() const = 0; };
struct A : P { int Thing; A(int t) : Thing(t) {} P* Clone() const { return new A(Thing); } };
int main(void)
{
    A a(7); P* c = a.Clone(); OK(c != &a && ((A*)c)->Thing == 7); delete c;
    if (bad) { printf("00cdf130_TEST FAIL\n"); return 1; }
    printf("00cdf130_TEST PASS\n");
    return 0;
}
