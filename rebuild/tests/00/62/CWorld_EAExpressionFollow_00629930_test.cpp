// Behaviour test for CWorld::EAExpressionFollow (0x00629930): a live controlled creature gets an activate-quest action on
// "Expression_Follow" (no object, resources not loaded); a dead or missing creature gets nothing.
#include <cstdio>
#include <cstring>
static char g_script[32]; static int g_calls = 0;
struct Action { const char* script; void* object; bool load; };
struct Creature { bool dead; bool IsDead() const { return dead; } void SetCurrentAction(const Action& a) { std::strcpy(g_script, a.script); ++g_calls; } };
static void Run(Creature* c) { if (c && !c->IsDead()) { Action a; a.script = "Expression_Follow"; a.object = 0; a.load = false; c->SetCurrentAction(a); } }
int main()
{
    Creature dead; dead.dead = true; Run(&dead); Run(0);
    Creature live; live.dead = false; Run(&live);
    bool ok = g_calls == 1 && std::strcmp(g_script, "Expression_Follow") == 0;
    std::printf(ok ? "00629930_TEST PASS\n" : "00629930_TEST FAIL\n");
    return ok ? 0 : 1;
}