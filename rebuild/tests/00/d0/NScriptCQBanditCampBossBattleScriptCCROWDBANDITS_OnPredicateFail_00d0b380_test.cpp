// Behaviour test for 00d0b380 NScript::CQ_BanditCampBossBattleScript::CCROWDBANDITS::OnPredicateFail (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct P { long AngryBanditNeeded; }; static void f(P &p, bool killedByHero) { if (killedByHero) ++p.AngryBanditNeeded; }
int main(void)
{
    P p; p.AngryBanditNeeded = 2; f(p, false); OK(p.AngryBanditNeeded == 2); f(p, true); OK(p.AngryBanditNeeded == 3);
    if (bad) { printf("00d0b380_TEST FAIL\n"); return 1; }
    printf("00d0b380_TEST PASS\n");
    return 0;
}
