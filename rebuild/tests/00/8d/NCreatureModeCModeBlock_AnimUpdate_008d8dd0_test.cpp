// Links the row's object: CModeBlock::AnimUpdate. Expected: while the creature with a combat component does nothing else and does not already play an unfinished blocking animation (type 0x1A), the blocking entry of the component becomes the main animation, with its flags, blend time and delay.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" void __fastcall Row(void* self, int, void* anim);
#pragma comment(linker, "/alternatename:@Row@12=?AnimUpdate@CModeBlock@NCreatureMode@@UAEXAAVCAnimateThing@@@Z")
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
static char g_self[0x40], g_creature[4], g_anim[0x60]; static Thing g_thing; static long g_combat, g_wrong, g_entry[4]; static bool g_acting; static int g_step; static void* g_init;
#pragma comment(linker, "/alternatename:?IsPerformingAnyAction@CThingCreatureBase@@QBE_NXZ=@Acting@4")
extern "C" bool __fastcall Acting(const void* self) { CHECK(self == g_creature); return g_acting; }
#pragma comment(linker, "/alternatename:?GetBlockingAnimationEntry@CTCCombat@@QBEABVCAnimationEntry@@XZ=@Entry@4")
extern "C" const void* __fastcall Entry(const void* self) { CHECK(self == &g_combat); CHECK(g_step++ == 0); return g_entry; }
#pragma comment(linker, "/alternatename:?GetAnimateThingFlags@CAnimationEntry@@QBEKXZ=@Flags@4")
extern "C" unsigned long __fastcall Flags(const void* self) { CHECK(self == g_entry); CHECK(g_step++ == 1); return 0x4321; }
#pragma comment(linker, "/alternatename:?Init@CAnimInit@@QAEXEKJW4EAnimUpdateMode@@_NKJ@Z=@InitAnim@36")
extern "C" void __fastcall InitAnim(void* self, int, unsigned char type, unsigned long group, long bank, long mode, bool loop, unsigned long flags, long priority)
{ CHECK(type == 0x1A && group == 0 && bank == 77 && mode == 1 && !loop && flags == 0x4321 && priority == 100); CHECK(g_step++ == 2); CHECK(((long*)self)[6] == 0 && ((long*)self)[7] == 0); g_init = self; }
#pragma comment(linker, "/alternatename:?GetDelayTime@CAnimationEntry@@QBEJXZ=@Delay@4")
extern "C" long __fastcall Delay(const void* self) { CHECK(self == g_entry); CHECK(g_step++ == 3); return 31; }
#pragma comment(linker, "/alternatename:?GetTimeToBlendIn@CAnimationEntry@@QBEJABVCThing@@@Z=@Blend@12")
extern "C" long __fastcall Blend(const void* self, int, const void* thing) { CHECK(self == g_entry && thing == &g_thing); CHECK(g_step++ == 4); return 41; }
#pragma comment(linker, "/alternatename:?SetMainAnim@CAnimateThing@@QAEXABVCAnimInit@@JJ@Z=@SetMain@20")
extern "C" void __fastcall SetMain(void* self, int, const void* init, long blend, long delay) { CHECK(self == g_anim && init == g_init && blend == 41 && delay == 31); CHECK(g_step++ == 5); }
int main()
{
    int combat, acting, how; At<void*>(g_self, 4) = &g_thing; At<void*>(g_self, 0x1C) = g_creature; g_entry[0] = 77;
    for (combat = 0; combat < 3; ++combat) for (acting = 0; acting < 2; ++acting) for (how = 0; how < 5; ++how) {
        Init(g_thing); Give(g_thing, 0x2F, &g_wrong); if (combat != 2) Give(g_thing, 0x31, &g_wrong); if (combat == 1) Give(g_thing, 0x30, &g_combat); if (combat == 2) { Init(g_thing); Hole(g_thing, 0x30, &g_wrong, &g_combat); } if (!combat) At<long>(&g_thing, 0x24) = ~0x10000;
        g_acting = acting != 0; g_step = 0; std::memset(g_anim, 0, sizeof g_anim); At<long>(g_anim, 4) = 5; At<long>(g_anim, 8) = 9; At<char>(g_anim, 0x50) = 0x1A; At<char>(g_anim, 0x51) = (char)~2; At<char>(g_anim, 0x54) = 2;
        if (how == 1) At<long>(g_anim, 8) = 5; if (how == 2) At<char>(g_anim, 0x51) = 2; if (how == 3) At<char>(g_anim, 0x50) = 0x1B; if (how == 4) At<char>(g_anim, 0x50) = 0x19;     // how == 0: the unfinished blocking animation
        Row(g_self, 0, g_anim); CHECK(g_step == (combat && !acting && how ? 6 : 0));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("008d8dd0_TEST PASS\n");
    return 0;
}
// Everything else that the object names: never reached.
