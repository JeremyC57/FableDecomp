// Behaviour test for 00f21720 NScript::CQ_ArenaScript::CNeedle::OnPersist (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct C { bool save; int n; void T(bool& v, bool d) { ++n; if (!save) v = d; } void T(long& v, long d) { ++n; if (!save) v = d; } };
struct R { bool EarlyTalk, ChamTalk; long HintNumber; void OnPersist(C& c) { c.T(EarlyTalk, false); c.T(ChamTalk, false); c.T(HintNumber, 0L); } };
int main(void)
{
    C c; c.save = false; c.n = 0; R r; r.EarlyTalk = r.ChamTalk = true; r.HintNumber = 4; r.OnPersist(c); OK(c.n == 3 && !r.EarlyTalk && !r.ChamTalk && r.HintNumber == 0);
    if (bad) { printf("00f21720_TEST FAIL\n"); return 1; }
    printf("00f21720_TEST PASS\n");
    return 0;
}
