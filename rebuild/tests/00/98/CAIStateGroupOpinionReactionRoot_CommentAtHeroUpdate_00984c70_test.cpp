#include <cstdio>
struct Log { int posted; long deed; };
struct Thing { bool dead; Log* log; };
static bool rule(Thing* t) { if (t != 0 && !t->dead) { if (t->log) { t->log->posted++; t->log->deed = 70; } } return true; }
int main()
{
    Log lg = { 0, 0 }; Thing alive = { false, &lg }; Thing dead = { true, &lg }; Thing nolog = { false, 0 };
    bool ok = rule(0) && rule(&dead) && rule(&nolog) && lg.posted == 0 && rule(&alive) && lg.posted == 1 && lg.deed == 70;
    if (!ok) { std::printf("00984c70_TEST FAIL\n"); return 1; }
    std::printf("00984c70_TEST PASS\n");
    return 0;
}