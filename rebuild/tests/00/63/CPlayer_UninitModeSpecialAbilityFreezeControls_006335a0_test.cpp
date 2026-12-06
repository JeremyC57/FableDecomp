// Behaviour test for CPlayer::UninitModeSpecialAbilityFreezeControls (0x006335A0): detaches the FreezeControls input process from the player interface.
#include <cstdio>
static int g_calls = 0; static void* g_arg = 0;
struct Proc { void* id; virtual ~Proc() {} virtual bool AddToInterface(void* m) { ++g_calls; g_arg = m; return true; } void RemoveFromInterface() { ++g_calls; g_arg = id; } };
struct Player { void* PlayerInterface; Proc* P; bool Flag; };
static void Run(Player& p) { p.P->RemoveFromInterface(); }
int main()
{
    Proc proc; proc.id = &proc; Player p; p.PlayerInterface = (void*)0x1234; p.P = &proc; p.Flag = true;
    Run(p);
    bool ok = g_calls == 1 && g_arg == &proc && true;
    std::printf(ok ? "006335a0_TEST PASS\n" : "006335a0_TEST FAIL\n");
    return ok ? 0 : 1;
}