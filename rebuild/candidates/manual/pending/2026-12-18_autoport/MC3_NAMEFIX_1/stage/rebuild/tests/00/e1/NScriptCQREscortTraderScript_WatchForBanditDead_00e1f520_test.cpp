// Behaviour test for 00e1f520 NScript::CQR_EscortTraderScript::WatchForBanditDead (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int frames = 0, killed_at = 3, term_at = -1, counter = 0; static bool flag = false;
static bool killed(void) { return frames >= killed_at; } static bool term(void) { return frames == term_at; }
static void f(void) { while (!killed()) { ++frames; if (term()) return; } if (term()) return; ++counter; }
int main(void)
{
    f(); OK(frames == 3 && counter == 1); frames = 0; counter = 0; flag = false; term_at = 2; f(); OK(frames == 2 && !(counter == 1));
    if (bad) { printf("00e1f520_TEST FAIL\n"); return 1; }
    printf("00e1f520_TEST PASS\n");
    return 0;
}
