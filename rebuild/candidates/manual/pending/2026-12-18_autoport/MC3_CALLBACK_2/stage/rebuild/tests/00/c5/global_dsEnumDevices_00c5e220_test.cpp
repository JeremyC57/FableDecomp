// Behaviour test for 00c5e220 _global::dsEnumDevices (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct G { unsigned long a, b, c, d; }; struct Desc { int type, flow; G id; char* iface; }; struct Ctx { G id; char path[260]; };
static int f(Desc* d, Ctx* c) { if (d->flow == 0) { G z = {0, 0, 0, 0}; if ((c->id.a == z.a && c->id.b == z.b && c->id.c == z.c && c->id.d == z.d) || (c->id.a == d->id.a && c->id.b == d->id.b && c->id.c == d->id.c && c->id.d == d->id.d)) { c->id = d->id; int i = 0; for (; i < 259 && d->iface[i]; i++) c->path[i] = d->iface[i]; c->path[i] = 0; c->path[259] = 0; return 0; } } return 1; }
int main(void)
{
    Desc d; d.type = 0; d.flow = 0; d.id.a = 7; d.id.b = d.id.c = d.id.d = 1; d.iface = (char*)"KS"; Ctx c; c.id.a = c.id.b = c.id.c = c.id.d = 0; OK(f(&d, &c) == 0 && c.id.a == 7 && c.path[0] == 'K'); d.flow = 1; OK(f(&d, &c) == 1); d.flow = 0; d.id.a = 9; OK(f(&d, &c) == 1);
    if (bad) { printf("00c5e220_TEST FAIL\n"); return 1; }
    printf("00c5e220_TEST PASS\n");
    return 0;
}
