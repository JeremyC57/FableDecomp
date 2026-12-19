// Behaviour test for 00d40860 NScript::CQ_GuildTrainingScript::CSpeedFriend::GetParentScript (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct P { int x; }; struct E { P *parent; }; static P *f(const E &e) { return e.parent; }
int main(void)
{
    P p; E e; e.parent = &p; OK(f(e) == &p);
    if (bad) { printf("00d40860_TEST FAIL\n"); return 1; }
    printf("00d40860_TEST PASS\n");
    return 0;
}
