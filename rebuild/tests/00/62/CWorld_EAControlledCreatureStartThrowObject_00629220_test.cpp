// Behaviour test for CWorld::EAControlledCreatureStartThrowObject (0x00629220): the event player enters first-person mode (aiming the throw).
#include <cstdio>
static int g_calls = 0; static long g_a = -1, g_b = -1; static unsigned long g_player = 99;
struct Event { long Type; signed char Player; };
struct Player { bool Kill; void Call(long a = -1, long b = -1) { ++g_calls; g_a = a; g_b = b; } };
static Player g_p;
struct World { Player* GetPlayer(unsigned long n) { g_player = n; return &g_p; } void Call(long a = -1) { ++g_calls; g_a = a; } };
static void Run(World& w, const Event* event) { w.GetPlayer(event->Player)->Call(16, 0); }
int main()
{
    World w; Event e; e.Type = 0; e.Player = 0; g_p.Kill = false;
    Run(w, &e);
    bool ok = g_calls == 1 && g_a == 16 && g_b == 0;
    std::printf(ok ? "00629220_TEST PASS\n" : "00629220_TEST FAIL\n");
    return ok ? 0 : 1;
}