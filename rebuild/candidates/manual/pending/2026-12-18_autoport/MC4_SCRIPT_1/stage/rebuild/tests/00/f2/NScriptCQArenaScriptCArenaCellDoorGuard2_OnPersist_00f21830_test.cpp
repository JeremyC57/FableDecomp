// Behaviour test for 00f21830 NScript::CQ_ArenaScript::CArenaCellDoorGuard2::OnPersist (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct C { bool save; int n; void T(bool& v, bool d) { ++n; if (!save) v = d; } };
struct R { bool EarlyTalk, ChamTalk; void OnPersist(C& c) { c.T(EarlyTalk, false); c.T(ChamTalk, false); } };
int main(void)
{
    C c; c.save = true; c.n = 0; R r; r.EarlyTalk = r.ChamTalk = true; r.OnPersist(c); OK(c.n == 2 && r.EarlyTalk && r.ChamTalk);
    if (bad) { printf("00f21830_TEST FAIL\n"); return 1; }
    printf("00f21830_TEST PASS\n");
    return 0;
}
