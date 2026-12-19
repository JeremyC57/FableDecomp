// Behaviour test for 00dca590 NScript::CQ_OpeningGraveyardSecretPassageScript::FadeObjectUp (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int frames = 0, term_at = -1; static float last = -1.0f; static int sets = 0;
static bool term(void) { return frames == term_at; }
static void f(void) { float a = 0.0f; do { ++frames; if (term()) return; last = a; ++sets; a += 0.05f; } while (a < 1.0f); if (!term()) { last = 1.0f; ++sets; } }
int main(void)
{
    f(); OK(last == 1.0f && sets == 21 && frames == 20); frames = 0; sets = 0; last = -1.0f; term_at = 3; f(); OK(sets == 2 && last > 0.04f && last < 0.06f);
    if (bad) { printf("00dca590_TEST FAIL\n"); return 1; }
    printf("00dca590_TEST PASS\n");
    return 0;
}
