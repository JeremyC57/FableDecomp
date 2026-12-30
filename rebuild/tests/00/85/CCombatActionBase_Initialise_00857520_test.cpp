// Links the row's object: CCombatActionBase::Initialise. Expected in this order: the variables are cleared, the creature picks one animation of the list, it is set with the times -1 and 1, the base is initialised, and for a strike action of a creature with a combat component the chain goes on.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?Initialise@CCombatActionBase@@UAEXXZ")
struct Pair { long Id; void* Tc; };
struct Thing { char Data[0x240]; Pair Map[12]; };                    // the parts of CThing the row reads: the component bits (+0x20) and the sorted component map (+0x44)
static void Init(Thing& t) { std::memset(&t, 0, sizeof t); At<Pair*>(&t, 0x44) = At<Pair*>(&t, 0x48) = t.Map; At<Pair*>(&t, 0x4C) = t.Map + 12; }
static void Give(Thing& t, long id, void* tc)
{
    Pair* p = At<Pair*>(&t, 0x48); for (; p > t.Map && p[-1].Id > id; --p) *p = p[-1];
    p->Id = id; p->Tc = tc; ++At<Pair*>(&t, 0x48); At<long>(&t, 0x20 + id / 32 * 4) |= 1L << id % 32;
}
static void Hole(Thing& t, long id, void* next, void* behind)        // the bit of id is set, the map has only id + 1: the search ends behind the last pair
{ Give(t, id + 1, next); At<long>(&t, 0x20 + id / 32 * 4) |= 1L << id % 32; At<Pair*>(&t, 0x48)->Tc = behind; }
static char g_self[0x100]; static Thing g_creature; static void* g_table[32]; static long g_animations[6], g_combat, g_wrong; static int g_step; static long g_pick; static bool g_strike;
#pragma comment(linker, "/alternatename:?ClearCombatActionVariables@CCombatActionBase@@IAEXXZ=@Clear@4")
extern "C" void __fastcall Clear(void* self) { CHECK(self == g_self); CHECK(g_step++ == 0); }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
extern "C" void* __fastcall Item(const void* self) { CHECK(self == g_self + 8); return &g_creature; }
#pragma comment(linker, "/alternatename:?GetAppropriateCombatAnimationFromList@CThingCreatureBase@@QBEJABV?$vector@PBVCAnimationEntry@@V?$allocator@PBVCAnimationEntry@@@std@@@std@@@Z=@Pick@12")
extern "C" long __fastcall Pick(const void* self, int, const void* list) { CHECK(self == &g_creature && list == g_self + 0xF0); CHECK(g_step++ == 1); return g_pick; }
#pragma comment(linker, "/alternatename:?SetAnimation@CCreatureActionBase@@IAEXABVCAnimationEntry@@MM@Z=@SetAnimation@20")
extern "C" void __fastcall SetAnimation(void* self, int, const void* entry, float a, float b) { CHECK(self == g_self && entry == (void*)(0x1000 + g_pick)); CHECK(a == -1.0f && b == 1.0f); CHECK(g_step++ == 2); }
#pragma comment(linker, "/alternatename:?Initialise@CCreatureActionBase@@UAEXXZ=@Base@4")
extern "C" void __fastcall Base(void* self) { CHECK(self == g_self); CHECK(g_step++ == 3); }
static bool __fastcall IsStrike(const void* self) { CHECK(self == g_self); CHECK(g_step++ == 4); return g_strike; }
#pragma comment(linker, "/alternatename:?SetNextComboChainPos@CTCCombat@@QAEXABVCCombatActionBase@@@Z=@Next@12")
extern "C" void __fastcall Next(void* self, int, const void* action) { CHECK(self == &g_combat && action == g_self); CHECK(g_step++ == 5); }
int main()
{
    int i, how; g_table[15] = (void*)IsStrike; At<void*>(g_self, 0) = g_table; for (i = 0; i < 6; ++i) g_animations[i] = 0x1000 + i; At<void*>(g_self, 0xF0) = g_animations; At<void*>(g_self, 0xF4) = g_animations + 6;
    for (g_pick = 0; g_pick < 6; ++g_pick) for (how = 0; how < 5; ++how) {
        Init(g_creature); Give(g_creature, 0x2F, &g_wrong); Give(g_creature, 0x31, &g_wrong); g_strike = how != 0; g_step = 0;
        if (how == 2 || how == 0) Give(g_creature, 0x30, &g_combat); if (how == 3) { Init(g_creature); Hole(g_creature, 0x30, &g_wrong, &g_combat); }
        if (how == 4) { At<long>(&g_creature, 0x24) = ~0x10000; }
        Row(g_self); CHECK(g_step == (how == 2 || how == 3 ? 6 : 5));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00857520_TEST PASS\n");
    return 0;
}
// Everything else that the object names: never reached.
