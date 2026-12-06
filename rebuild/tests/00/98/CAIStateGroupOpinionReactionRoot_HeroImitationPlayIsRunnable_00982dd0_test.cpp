#include <cstdio>
enum ECreatureType { NOT_HUMAN=0, HUMAN_CHILD=1, HUMAN_ADULT=2 };
struct Creature { ECreatureType t; ECreatureType GetCreatureType() const { return t; } };
struct Root { Creature* c; bool HeroImitationPlayIsRunnable() { return c->GetCreatureType() == HUMAN_CHILD; } };
static bool run(ECreatureType t) { Creature c = { t }; Root r = { &c }; return r.HeroImitationPlayIsRunnable(); }
int main()
{
    if (!(run(HUMAN_CHILD) && !run(NOT_HUMAN) && !run(HUMAN_ADULT))) { std::printf("00982dd0_TEST FAIL\n"); return 1; }
    std::printf("00982dd0_TEST PASS\n");
    return 0;
}