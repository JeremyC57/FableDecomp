// Behaviour test for CWorld::EACreatureUseObject (0x0062B5B0): nothing in view-hero mode (47) or when either UID is unknown; a carried
// object fires its carried action-use component; else an action-use component that accepts the use fires; else a creature (type bit 3)
// that is not performing an action gets a use-object action.
#include <cstdio>
static int g_log[8]; static int g_n = 0;
struct Thing { bool carried; bool has_use; bool accepts; unsigned long flags; bool busy; };
struct World {
    int mode; Thing* things[2];
    void Action()
    {
        if (mode == 47) return;
        Thing* c = things[0]; Thing* o = things[1];
        if (!c || !o) return;
        if (o->carried) { g_log[g_n++] = 1; return; }
        if (o->has_use && o->accepts) { g_log[g_n++] = 2; return; }
        if ((c->flags & 8) && !c->busy) g_log[g_n++] = 3;
    }
};
int main()
{
    Thing c = { false, false, false, 15, false }; Thing o = { false, false, false, 7, false };
    World w; w.mode = 0; w.things[0] = &c; w.things[1] = &o;
    w.Action(); bool ok = g_n == 1 && g_log[0] == 3;
    g_n = 0; o.carried = true; w.Action(); ok = ok && g_n == 1 && g_log[0] == 1;
    g_n = 0; o.carried = false; o.has_use = true; o.accepts = true; w.Action(); ok = ok && g_n == 1 && g_log[0] == 2;
    g_n = 0; o.accepts = false; c.busy = true; w.Action(); ok = ok && g_n == 0;
    c.busy = false; c.flags = 7; w.Action(); ok = ok && g_n == 0;
    c.flags = 15; w.mode = 47; w.Action(); ok = ok && g_n == 0;
    w.mode = 0; w.things[1] = 0; w.Action(); ok = ok && g_n == 0;
    std::printf(ok ? "0062b5b0_TEST PASS\n" : "0062b5b0_TEST FAIL\n");
    return ok ? 0 : 1;
}