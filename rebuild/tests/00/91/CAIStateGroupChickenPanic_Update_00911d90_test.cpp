// Behaviour test for 0x00911D90 CAIStateGroup_ChickenPanic::Update: links the row's object. As long as the last attacker is less than 8 away (height does not count) the chicken runs to the nearest place to flee to, if there is one, and waits; then the state ends.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?AIAction_DoNothing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ=@Nothing@4")
#pragma comment(linker, "/alternatename:?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z=@Move@60")
#pragma comment(linker, "/alternatename:?GetNearestFleePosition@CTCCreatureNavigation@@QBE_NABVC3DVector@@MAAV2@@Z=@Flee@20")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Pos@4")
#pragma comment(linker, "/alternatename:?PeekPos@CThingPhysical@@QBEABVC3DVector@@XZ=@Peek@4")
#pragma comment(linker, "/alternatename:?Terminate@CAIStateGroupBase@@QAEXXZ=@End@4")
#pragma comment(linker, "/alternatename:@Row@4=?Update@CAIStateGroup_ChickenPanic@@UAEXXZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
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
static char g_attacker[16]; static Vector g_here, g_there, g_peek, g_flee; struct Round { int attacker, way, place, go; }; static Round g_rounds[8]; static int g_round;
static const float g_ways[6][2] = { { 7.99f, 0 }, { 0, -7.5f }, { -5, 6 }, { 8, 0 }, { 0, 8 }, { 5, -7 } };   // the first three are near
static void Next() { Round& r = g_rounds[g_round]; g_here.X = 100; g_here.Y = 200; g_here.Z = 50; g_there.X = 100 + g_ways[r.way][0]; g_there.Y = 200 + g_ways[r.way][1]; g_there.Z = 950; g_flee.X = 3.0f + g_round; }
extern "C" void* __fastcall Item(const void* self) { WANT(self == g_creature + 0xF4); return g_rounds[g_round].attacker ? g_attacker : 0; }
extern "C" const Vector* __fastcall Pos(const void* self) { WANT(self == g_creature || self == g_attacker); return self == g_creature ? &g_here : &g_there; }
extern "C" const Vector* __fastcall Peek(const void* self) { WANT(self == g_attacker); return &g_peek; }
extern "C" bool __fastcall Flee(const void* self, int, const Vector* from, float distance, Vector* to) { WANT(self == g_part && from == &g_peek && distance == 8); Say(1); *to = g_flee; return g_rounds[g_round].place != 0; }
extern "C" long __fastcall Move(void* self, int, long repeat, Vector to, float near_, bool* reached, long movement, unsigned long one, unsigned long two, unsigned long three, const void* thing, unsigned long four, float distance)
{ WANT(self == g_self && repeat == 1 && to.X == g_flee.X && to.Y == 4 && to.Z == 5 && near_ == 1 && !*reached && movement == 5 && (one & 0xff) == 1 && (two & 0xff) == 0 && (three & 0xff) == 1 && !thing && (four & 0xff) == 1 && distance == 0); *reached = true; Say(2); return Random(5); }
extern "C" long __fastcall Nothing(void* self) { WANT(self == g_self); Say(3); int go = g_rounds[g_round].go; if (g_round < 7) ++g_round; Next(); return go; }
extern "C" void __fastcall End(void* self) { WANT(self == g_self); Say(4); }
extern "C" void __fastcall Row(void* self);
int main()
{
    g_flee.Y = 4; g_flee.Z = 5;
    for (int test = 0; test < 3000; ++test) {
        int i; for (i = 0; i < 8; ++i) { Round& r = g_rounds[i]; r.attacker = Random(6) != 0; r.way = Random(4) ? Random(3) : Random(6); r.place = Random(3) != 0; r.go = Random(5) ? 4 : Random(4); } g_rounds[7].go = 1; Creature(7, true); g_round = g_logged = g_wanted = 0; Next();
        for (i = 0; i < 8; ++i) { const Round& r = g_rounds[i]; if (!r.attacker || r.way > 2) break; Want(1); if (r.place) Want(2); Want(3); if (r.go != 4) break; } Want(4);
        Row(g_self); WANT(AsWanted()); if (g_bad) break;
    }
    printf(g_bad ? "00911d90_TEST FAIL\n" : "00911d90_TEST PASS\n");
    return g_bad ? 1 : 0;
}
