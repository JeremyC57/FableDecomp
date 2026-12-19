// Behaviour test for 00802640 CTCTargetingPlayer::GetPBestThingForProjectileTargetingLock (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct O { int v; }; struct P { O* item; O* GetPItem() const { return item; } }; struct T { P p; O* f() const { return p.GetPItem(); } };
int main(void)
{
    O o; T t; t.p.item = &o; OK(t.f() == &o); t.p.item = 0; OK(t.f() == 0);
    if (bad) { printf("00802640_TEST FAIL\n"); return 1; }
    printf("00802640_TEST PASS\n");
    return 0;
}
