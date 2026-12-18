// Behaviour test for 0052f350 NUISystem::CComponent::IsAllowedToScroll (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { unsigned char A; unsigned char TA; C *PParent; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
bool f(const C &c) { if (c.A && c.PParent && c.PParent->TA) return true; return false; }
int main(void)
{
    C c;
    C p; p.TA = 1; c.A = 1; c.PParent = &p; OK(f(c)); p.TA = 0; OK(!f(c)); p.TA = 1; c.A = 0; OK(!f(c)); c.A = 1; c.PParent = 0; OK(!f(c));
    if (bad) { printf("0052f350_TEST FAIL\n"); return 1; }
    printf("0052f350_TEST PASS\n");
    return 0;
}
