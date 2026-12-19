// Behaviour test for 00d40880 NScript::CQ_GuildTrainingScript::CSpeedFriend::OnPredicateFail (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int touched = 0; static void f(void) { }
int main(void)
{
    f(); OK(touched == 0);
    if (bad) { printf("00d40880_TEST FAIL\n"); return 1; }
    printf("00d40880_TEST PASS\n");
    return 0;
}
