// Behaviour test for CWorld::EAToggleKillEverythingMode (0x00629570): toggle the event player's kill-everything (debug) mode.
#include <cstdio>
static int g_calls = 0; static long g_a = -1, g_b = -1; static unsigned long g_player = 99;
struct Event { long Type; signed char Player; };
struct Player { bool Kill; void Call(long a = -1, long b = -1) { ++g_calls; g_a = a; g_b = b; } };
static Player g_p;
struct World { Player* GetPlayer(unsigned long n) { g_player = n; return &g_p; } void Call(long a = -1) { ++g_calls; g_a = a; } };
static void Run(World& w, const Event* event) { Player* p = w.GetPlayer(event->Player); p->Kill = !p->Kill; }
int main()
{
    World w; Event e; e.Type = 0; e.Player = 0; g_p.Kill = false;
    Run(w, &e);
    bool ok = g_p.Kill == true;
    std::printf(ok ? "00629570_TEST PASS\n" : "00629570_TEST FAIL\n");
    return ok ? 0 : 1;
}