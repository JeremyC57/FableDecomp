// Behaviour test for 00c5daa0 CDSoundAccelerationQuery::FindDeviceInterfaceCallback (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct G { unsigned long a, b, c, d; };
struct Desc { int type, flow; G id; char* iface; };
struct Owner { char path[260]; };
struct Ctx { G id; Owner* owner; };
static int f(Desc* d, Ctx* c)
{
    if (d->flow == 0) {
        bool any = c->id.a == 0 && c->id.b == 0 && c->id.c == 0 && c->id.d == 0;
        bool same = c->id.a == d->id.a && c->id.b == d->id.b && c->id.c == d->id.c && c->id.d == d->id.d;
        if (any || same) {
            c->id = d->id; int i = 0;
            for (; i < 259 && d->iface[i]; i++) c->owner->path[i] = d->iface[i];
            c->owner->path[i] = 0; c->owner->path[259] = 0;
            return 0;
        }
    }
    return 1;
}
int main(void)
{
    Owner o; Desc d; d.type = 0; d.flow = 0; d.id.a = 7; d.id.b = d.id.c = d.id.d = 1; d.iface = (char*)"KS";
    Ctx c; c.id.a = c.id.b = c.id.c = c.id.d = 0; c.owner = &o;
    OK(f(&d, &c) == 0 && c.id.a == 7 && o.path[0] == 'K' && o.path[2] == 0);
    d.flow = 1; OK(f(&d, &c) == 1);
    d.flow = 0; d.id.a = 9; OK(f(&d, &c) == 1);
    printf(bad ? "00c5daa0_TEST FAIL\n" : "00c5daa0_TEST PASS\n");
    return bad;
}
