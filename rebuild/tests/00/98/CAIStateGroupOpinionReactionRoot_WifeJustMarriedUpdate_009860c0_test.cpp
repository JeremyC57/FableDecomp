#include <cstdio>
struct Log { int posted; long deed; };
struct Thing { Log* log; };
static bool rule(Thing* t) { if (t->log) { t->log->posted++; t->log->deed = 83; } return true; }
int main()
{
    Log lg = { 0, 0 }; Thing with = { &lg }; Thing without = { 0 };
    bool ok = rule(&without) && lg.posted == 0 && rule(&with) && lg.posted == 1 && lg.deed == 83;
    if (!ok) { std::printf("009860c0_TEST FAIL\n"); return 1; }
    std::printf("009860c0_TEST PASS\n");
    return 0;
}