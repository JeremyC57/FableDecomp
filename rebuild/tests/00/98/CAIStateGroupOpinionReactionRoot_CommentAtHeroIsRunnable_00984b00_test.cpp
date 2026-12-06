#include <cstdio>
struct Thing { bool dead; unsigned long words[9]; bool IsDead() const { return dead; } bool HasTC(int t) const { return (words[t >> 5] & (1u << (t & 31))) != 0; } };
struct Root { Thing* target; bool CommentAtHeroIsRunnable() { return target != 0 && !target->IsDead() && target->HasTC(81); } };
static bool run(Thing* t) { Root r = { t }; return r.CommentAtHeroIsRunnable(); }
static bool runw(bool dead, bool tc) { Thing t; t.dead = dead; for (int i = 0; i < 9; ++i) t.words[i] = 0; if (tc) t.words[2] = 0x20000; return run(&t); }
int main()
{
    if (!(!run(0) && runw(false,true) && !runw(true,true) && !runw(false,false))) { std::printf("00984b00_TEST FAIL\n"); return 1; }
    std::printf("00984b00_TEST PASS\n");
    return 0;
}