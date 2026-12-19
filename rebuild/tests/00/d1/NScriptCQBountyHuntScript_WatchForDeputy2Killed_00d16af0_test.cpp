// Behaviour test for 00d16af0 NScript::CQ_BountyHuntScript::WatchForDeputy2Killed (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int frames = 0, killed_at = 3, term_at = -1, counter = 0; static bool flag = false;
static bool killed(void) { return frames >= killed_at; } static bool term(void) { return frames == term_at; }
static void f(void) { while (!killed()) { ++frames; if (term()) return; } if (term()) return; flag = true; }
int main(void)
{
    f(); OK(frames == 3 && flag); frames = 0; counter = 0; flag = false; term_at = 2; f(); OK(frames == 2 && !(flag));
    if (bad) { printf("00d16af0_TEST FAIL\n"); return 1; }
    printf("00d16af0_TEST PASS\n");
    return 0;
}
