// Behaviour test for 0x0093E090 CAIStateGroup_MeleeCombatNearby2::MoveToEnemyCreatureCombatPosition: links the row's object. The creature goes to the place that the combat manager prefers, until it stands there or the state can not go on (true). The place is asked again when its number and the frame give a multiple of five or after more than six frames. Not in the melee any more, or another answer than 2, 3, 4: false. Answer 3: its prong is marked as invalid while it is in the melee.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z=@Move@60")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
#pragma comment(linker, "/alternatename:?GetPreferredPos@CCombatManager@@QBE?AVC3DVector@@ABVCThingCreatureBase@@@Z=@Preferred@16")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@World@4")
#pragma comment(linker, "/alternatename:?IsEnemyCreatureInCombatPosition@CAIStateGroup_MeleeCombatNearby2@@ABE_NXZ=@There@4")
#pragma comment(linker, "/alternatename:?IsInMeleeAsAttacker@CThingCreatureBase@@QBE_NXZ=@Melee@4")
#pragma comment(linker, "/alternatename:?SetAttackerProngAsInvalid@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z=@Prong@12")
#pragma comment(linker, "/alternatename:@Row@4=?MoveToEnemyCreatureCombatPosition@CAIStateGroup_MeleeCombatNearby2@@AAE_NXZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
static unsigned long g_seed = 77; static int Random(int n) { g_seed = g_seed * 0x343FD + 0x269EC3; return (int)((g_seed >> 16) % n); }
static int g_log[256], g_logged, g_want[256], g_wanted; static void Say(int what) { g_log[g_logged++ & 255] = what; } static void Want(int what) { g_want[g_wanted++ & 255] = what; }
static bool AsWanted() { return g_logged == g_wanted && g_logged < 256 && memcmp(g_log, g_want, g_logged * sizeof(int)) == 0; }
struct Vector { float X, Y, Z; }; struct Component { long type; void* object; }; static char g_self[0x40], g_brain[0x40], g_creature[0x200], g_part[16]; static Component g_components[8];
static void Creature(int type, bool has)                                 // the creature's components in order of their type, with or without the one that is asked for
{
    int n = 0, i, below = Random(4), above = Random(4); memset(g_creature, 0, sizeof g_creature); At<void*>(g_self, 4) = g_brain; At<void*>(g_brain, 0x18) = g_creature;
    for (i = 0; i < below; ++i) { g_components[n].type = type - below + i; g_components[n++].object = (void*)1; } if (has) { g_components[n].type = type; g_components[n++].object = g_part; } for (i = 0; i < above; ++i) { g_components[n].type = type + 1 + i; g_components[n++].object = (void*)2; }
    for (i = 0; i < n; ++i) At<unsigned long>(g_creature, 0x20 + 4 * (g_components[i].type >> 5)) |= 1ul << (g_components[i].type & 31); At<void*>(g_creature, 0x44) = g_components; At<void*>(g_creature, 0x48) = g_components + n; At<void*>(g_creature, 0x4C) = g_components + 8;
}
static char g_world[0x80], g_manager[16], g_enemy[16]; static long g_frame; static float g_place; struct Round { int runs, there, melee, answer, still; long frames; }; static Round g_rounds[8]; static int g_round; static bool g_moved;
static bool __fastcall Runs(void* self, int, unsigned long flag) { WANT(self == g_self && (flag & 0xff) == 1); Say(1); return g_rounds[g_round].runs != 0; }
extern "C" void* __fastcall World(const void* self) { WANT(self == g_self); return g_world; }
extern "C" long __fastcall Frame() { return g_frame; }
extern "C" bool __fastcall There(const void* self) { WANT(self == g_self); Say(2); g_moved = false; return g_rounds[g_round].there != 0; }
extern "C" bool __fastcall Melee(const void* self) { WANT(self == g_creature); Say(3); return (g_moved ? g_rounds[g_round - 1].still : g_rounds[g_round].melee) != 0; }
extern "C" void* __fastcall Preferred(const void* self, int, Vector* out, const void* creature) { WANT(self == g_manager && creature == g_creature); Say(4); g_place += 1; out->X = g_place; out->Y = -g_place; out->Z = g_place * 2; return out; }
extern "C" long __fastcall Move(void* self, int, long repeat, Vector to, float near_, bool* reached, long movement, unsigned long one, unsigned long two, unsigned long three, const void* thing, unsigned long four, float distance)
{ WANT(self == g_self && repeat == 2 && to.X == g_place && to.Y == -g_place && to.Z == g_place * 2 && near_ == 0.5f && *reached == (g_round > 0) && movement == 5 && (one & 0xff) == 1 && (two & 0xff) == 0 && (three & 0xff) == 1 && thing == g_enemy && (four & 0xff) == 0 && distance == 0); *reached = true; Say(5); g_frame += g_rounds[g_round].frames; g_moved = g_rounds[g_round].answer == 3; return g_rounds[g_round++].answer; }
extern "C" void* __fastcall Item(const void* self) { WANT(self == g_self + 0x14); return g_enemy; }
extern "C" void __fastcall Prong(void* self, int, void* creature) { WANT(self == g_manager && creature == g_creature); Say(6); }
extern "C" bool __fastcall Row(void* self);
static bool Plan(unsigned __int64 number)
{
    long frame = g_frame, last = frame; Want(4); Want(1); if (!g_rounds[0].runs) return true;
    for (int i = 0;; ++i) {
        const Round& r = g_rounds[i]; Want(2); if (r.there) return true; Want(3); if (!r.melee) return false; if ((number + frame) % 5 == 0 || frame - last > 6) { Want(4); last = frame; }
        Want(5); frame += r.frames; if (r.answer == 3) { Want(3); if (r.still) Want(6); } else if (r.answer != 4 && r.answer != 2) return false; Want(1); if (!g_rounds[i + 1].runs) return true;
    }
}
int main()
{
    static void* table[16]; int i; for (i = 0; i < 16; ++i) table[i] = (void*)Never; table[14] = (void*)Runs; At<void*>(g_self, 0) = table; At<void*>(g_world, 0x4C) = g_manager;
    for (int test = 0; test < 5000; ++test) {
        for (i = 0; i < 8; ++i) { Round& r = g_rounds[i]; r.runs = Random(12) != 0; r.there = Random(12) == 0; r.melee = Random(12) != 0; r.answer = Random(8) ? 2 + Random(3) : Random(7); r.still = Random(2); r.frames = Random(3) ? 1 + Random(3) : Random(9); } g_rounds[7].there = 1;
        Creature(7, Random(3) != 0); unsigned __int64 number = ((unsigned __int64)Random(0x7FFF) << 40) + Random(0x7FFF) * 65536 + Random(0x7FFF); At<unsigned __int64>(g_creature, 0x18) = number; g_frame = Random(1000); g_round = g_logged = g_wanted = 0; g_moved = false; g_place = 0;
        bool want = Plan(number); WANT(Row(g_self) == want && AsWanted()); if (g_bad) break;
    }
    printf(g_bad ? "0093e090_TEST FAIL\n" : "0093e090_TEST PASS\n");
    return g_bad ? 1 : 0;
}
