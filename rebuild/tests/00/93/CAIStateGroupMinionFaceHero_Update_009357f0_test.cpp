// Behaviour test for 0x009357F0 CAIStateGroup_MinionFaceHero::Update: links the row's object. For up to six seconds the minion looks at the living hero; it ends earlier when it sees the player and the hero is less than 2.2 away, or when an action does not answer as expected.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@Point@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?AIAction_DoNothing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ=@Nothing@4")
#pragma comment(linker, "/alternatename:?AIAction_LookAtThing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@$$CBVCThing@@@@JM@Z=@Look@28")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Pos@4")
#pragma comment(linker, "/alternatename:?IsPlayerLineOfSight@CTCPerceiveThing@@QBE_NXZ=@Sight@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@Set@12")
#pragma comment(linker, "/alternatename:?Terminate@CAIStateGroupBase@@QAEXXZ=@End@4")
#pragma comment(linker, "/alternatename:@Row@4=?Update@CAIStateGroup_MinionFaceHero@@UAEXXZ")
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
static char g_hero[0x100]; static long g_frame; static Vector g_here, g_there; extern "C" { long g_fps; } struct Pointer { const void* table; const void* item; }; static const void* g_pointer;
struct Round { int hero, look, sight, after, way, go; long frames; }; static Round g_rounds[8]; static int g_round, g_state;   // hero: 0 none, 1 dead, 2 alive
static const float g_ways[6][3] = { { 2, 0.5f, -0.5f }, { 0, 0, 2.1f }, { -1.2f, 1.2f, 1.2f }, { 2, 1, 0.1f }, { 0, 0.5f, 2.25f }, { -2.25f, 0, 0 } };                                // the first three are near
static void Next() { const Round& r = g_rounds[g_round]; g_state = r.hero; g_hero[0x91] = (char)(g_state == 1 ? 0xFF : 0xFE); g_here.X = 10; g_here.Y = 20; g_here.Z = 30; g_there.X = 10 + g_ways[r.way][0]; g_there.Y = 20 + g_ways[r.way][1]; g_there.Z = 30 + g_ways[r.way][2]; }
extern "C" long __fastcall Frame() { return g_frame; }
extern "C" void* __fastcall Item(const void* self) { WANT(self == g_self + 0x14); return g_state ? g_hero : 0; }
extern "C" void* __fastcall Point(Pointer* self) { self->table = self->item = 0; g_pointer = self; return self; }
extern "C" void __fastcall Set(Pointer* self, int, const void* item) { WANT(self == g_pointer && self->table != 0 && !self->item); self->item = item; }
extern "C" long __fastcall Look(void* self, int, long repeat, Pointer at, long part, float fov) { WANT(self == g_self && repeat == 1 && &at == g_pointer && at.item == g_hero && part == 0xF && fov == 0.0027777f); Say(1); return g_rounds[g_round].look; }
extern "C" bool __fastcall Sight(const void* self) { WANT(self == g_part); Say(2); g_state = g_rounds[g_round].after; g_hero[0x91] = (char)(g_state == 1 ? 1 : 0); return g_rounds[g_round].sight != 0; }
extern "C" const Vector* __fastcall Pos(const void* self) { WANT(self == g_creature || self == g_hero); return self == g_creature ? &g_here : &g_there; }
extern "C" long __fastcall Nothing(void* self) { WANT(self == g_self); Say(3); int go = g_rounds[g_round].go; g_frame += g_rounds[g_round].frames; if (g_round < 7) ++g_round; Next(); return go; }
extern "C" void __fastcall End(void* self) { WANT(self == g_self); Say(4); }
extern "C" void __fastcall Row(void* self);
int main()
{
    for (int test = 0; test < 5000; ++test) {
        int i; for (i = 0; i < 8; ++i) { Round& r = g_rounds[i]; r.hero = Random(10) ? 2 : Random(2); r.look = Random(10) ? 2 : Random(5); r.sight = Random(3) != 0; r.after = Random(6) ? 2 : Random(2); r.way = Random(4) ? 3 + Random(3) : Random(3); r.go = Random(8) ? 4 : Random(5); r.frames = Random(4) * 30; } g_rounds[7].hero = 0;
        bool sees = Random(4) != 0; Creature(0x34, sees); g_fps = Random(2) ? 30 : 20; g_frame = Random(1000); g_round = g_logged = g_wanted = 0; Next(); long passed = 0;
        for (i = 0;; ++i) { const Round& r = g_rounds[i]; if (r.hero != 2 || passed > g_fps * 6) break; Want(1); if (r.look != 2) break; if (sees) { Want(2); if (r.sight && r.after == 2 && r.way < 3) break; } Want(3); passed += r.frames; if (r.go != 4) break; } Want(4);
        Row(g_self); WANT(AsWanted()); if (g_bad) break;
    }
    printf(g_bad ? "009357f0_TEST FAIL\n" : "009357f0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
