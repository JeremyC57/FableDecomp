// Links the row's object: CPSCManager::AllocatePSC(name). The registered class whose name is not above the asked one at its place (LowerBound, in the row's object too) makes the component: its function is called and the result comes back; no
// class of that name gives 0. Names are string objects or empty; two objects of equal text are equal.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Text { const char* Chars; };
struct Pair { const Text* Name; void* (__cdecl* Make)(); long Type; const Text* Gui; };   // the name, then the 12 bytes of the registered class
struct Map { Pair *first, *last, *end; };
static Pair g_pairs[5]; static Map g_map = { g_pairs, g_pairs + 4, g_pairs + 5 };     // the fifth place is reserved, not in use
static int g_calls = 0; static char g_made[4];
static void* __cdecl Make0() { ++g_calls; return &g_made[0]; } static void* __cdecl Make1() { ++g_calls; return &g_made[1]; } static void* __cdecl Make2() { ++g_calls; return &g_made[2]; } static void* __cdecl Make3() { ++g_calls; return 0; }
extern "C" void* __fastcall Row(Map* self, int, const Text** name);
#pragma comment(linker, "/alternatename:@Row@12=?AllocatePSC@CPSCManager@NParticleEngine@@QAEPAVCPSCBase@2@ABVCCharString@@@Z")
int main()
{
    static const Text names[8] = { { "b" }, { "bb" }, { "d" }, { "a" }, { "b" }, { "c" }, { "d" }, { "e" } }; static const int found[9] = { 1, 2, 3, -1, 1, -1, 3, -1, 0 }; int i; Text empty;
    g_pairs[0].Name = 0; g_pairs[0].Make = Make0; g_pairs[1].Name = &names[0]; g_pairs[1].Make = Make1; g_pairs[2].Name = &names[1]; g_pairs[2].Make = Make2; g_pairs[3].Name = &names[2]; g_pairs[3].Make = Make3; g_pairs[4].Name = &names[7]; g_pairs[4].Make = Make0;
    for (i = 0; i < 9; ++i) { const Text* name = i < 8 ? &names[i] : 0; g_calls = 0; void* r = Row(&g_map, 0, &name); CHECK(g_calls == (found[i] >= 0)); CHECK(r == (found[i] < 0 || found[i] == 3 ? 0 : (void*)&g_made[found[i]])); } (void)empty;
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00af28c0_TEST PASS\n");
    return 0;
}
