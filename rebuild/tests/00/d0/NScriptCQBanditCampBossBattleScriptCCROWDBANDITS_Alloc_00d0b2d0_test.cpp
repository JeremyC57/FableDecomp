// Behaviour test for 00d0b2d0 NScript::CQ_BanditCampBossBattleScript::CCROWDBANDITS::Alloc (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct P { int game; }; struct E { int game; P *parent; void *data; }; static int news = 0;
static E *f(P &p, void *d) { E *e = new E; ++news; e->game = p.game; e->parent = &p; e->data = d; return e; }
int main(void)
{
    P p; p.game = 7; int d; E *e = f(p, &d); OK(news == 1 && e->game == 7 && e->parent == &p && e->data == &d); delete e;
    if (bad) { printf("00d0b2d0_TEST FAIL\n"); return 1; }
    printf("00d0b2d0_TEST PASS\n");
    return 0;
}
