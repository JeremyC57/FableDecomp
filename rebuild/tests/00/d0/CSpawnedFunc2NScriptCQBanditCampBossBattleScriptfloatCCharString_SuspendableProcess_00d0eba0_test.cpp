// Behaviour test for 00d0eba0 CSpawnedFunc2<NScript::CQ_BanditCampBossBattleScript,float,CCharString>::SuspendableProcess (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static float gotf = 0; static const char* gots = 0; struct S { void F(float f, const char* s) { gotf = f; gots = s; } };
struct P { void (S::*Func)(float, const char*); S* PClass; float Par1; const char* Par2; bool StopRunning; void SuspendableProcess() { (PClass->*Func)(Par1, Par2); StopRunning = true; } };
int main(void)
{
    S s; P p; p.Func = &S::F; p.PClass = &s; p.Par1 = 2.5f; p.Par2 = "x"; p.StopRunning = false; p.SuspendableProcess(); OK(gotf == 2.5f && gots == p.Par2 && p.StopRunning);
    if (bad) { printf("00d0eba0_TEST FAIL\n"); return 1; }
    printf("00d0eba0_TEST PASS\n");
    return 0;
}
