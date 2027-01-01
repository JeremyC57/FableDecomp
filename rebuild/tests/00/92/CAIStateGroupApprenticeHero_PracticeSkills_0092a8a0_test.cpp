// Links the row's object: CAIStateGroup_ApprenticeHero::PracticeSkills. At the dummy the creature repeats the exercise of its kind (+0x1C) 5 to 14 times: it looks at the dummy, plays one or two actions and now and then walks about.
// Every step can fail and ends the practice; the test lets each step fail in its turn and compares what was called with the list that Practise writes down.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
static char g_log[8192];                                             // what the row called, in order
static void Log(const char* format, ...) { va_list v; va_start(v, format); std::vsprintf(g_log + std::strlen(g_log), format, v); va_end(v); std::strcat(g_log, " "); }
#define EXPECT(text) do { if (std::strcmp(g_log, text)) { if (++g_bad < 20) std::printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, text); } g_log[0] = 0; } while (0)
extern "C" bool __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?PracticeSkills@CAIStateGroup_ApprenticeHero@@MAE_NXZ")
static char g_self[0x140], g_thing[0x110], g_other[0x110]; static long g_map[5][2]; static void* g_table[160];
static void Wrong() { std::printf("unexpected virtual call\n"); std::exit(1); }
static void Component(char* thing, long type, const void* component)  // the thing has this component and those beside it in the list, or not (0): then the bits of all others are set
{
    int i; for (i = 0; i < 9; ++i) At<unsigned long>(thing, 0x20 + 4 * i) = component ? 0 : 0xFFFFFFFF; At<unsigned long>(thing, 0x20 + type / 32 * 4) ^= 1ul << type % 32;
    for (i = 0; i < 5; ++i) { g_map[i][0] = type - 2 + i; g_map[i][1] = (long)(g_table + i); } g_map[2][1] = (long)component; At<void*>(thing, 0x44) = g_map; At<void*>(thing, 0x48) = g_map + 4; At<void*>(thing, 0x4C) = g_map + 5;
}
static void Clear() { int i; std::memset(g_self, 0, sizeof g_self); std::memset(g_thing, 0, sizeof g_thing); std::memset(g_other, 0, sizeof g_other); for (i = 0; i < 160; ++i) g_table[i] = (void*)Wrong; At<void*>(g_self, 0) = g_table; }
static char g_brain[0x20];
static void Group() { Clear(); std::memset(g_brain, 0, sizeof g_brain); At<void*>(g_self, 4) = g_brain; At<void*>(g_brain, 0x18) = g_thing; }        // the state group, its brain and the brain's creature
static int g_strings = 0;                                             // how many strings live; a string of this test holds the pointer to its text
extern "C" void* __fastcall MakeString(const char** self, int, const char* text, long length) { CHECK(length == -1); *self = text; ++g_strings; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
extern "C" void __fastcall FreeString(const char** self) { --g_strings; *self = "freed"; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static unsigned long g_seed;
extern "C" unsigned long* __fastcall Seed(const void* self) { CHECK(self == g_self); return &g_seed; }
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ=@Seed@4")
extern "C" void __fastcall Destroy(void* self, int, const char** slot) { CHECK(self == g_self); Log("destroy:%s", *slot); }
#pragma comment(linker, "/alternatename:?DestroyItem@CAIStateGroupBase@@IAEXABVCCharString@@@Z=@Destroy@12")
extern "C" void __fastcall Create(void* self, int, const char** item, const char** slot) { CHECK(self == g_self); Log("item:%s:%s", *item, *slot); }
#pragma comment(linker, "/alternatename:?CreateItem@CAIStateGroupBase@@IAEXABVCCharString@@0@Z=@Create@16")
static const float LookFov = 0.01f;                                   // a static number of the file
static char g_want[8192]; static int g_step, g_failAt; static bool g_dummy; static unsigned long g_first, g_later; static int g_draws; static bool g_change;     // g_change: the kind goes from 1 to 0 with the first walk; only so the row plays two animations
static void Want(const char* text) { std::strcat(g_want, text); }
static bool Good() { return ++g_step != g_failAt; }                  // the result of the next step
extern "C" bool __fastcall GetDummy(void* self) { CHECK(self == g_self); At<void*>(g_self, 0x18) = g_dummy ? g_other : 0; Log("dummy"); return g_dummy; }
#pragma comment(linker, "/alternatename:?GetDummy@CAIStateGroup_ApprenticeHero@@IAE_NXZ=@GetDummy@4")
extern "C" long __fastcall Nothing(void* self) { CHECK(self == g_self); Log("nothing"); return 2; }
#pragma comment(linker, "/alternatename:?AIAction_DoNothing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ=@Nothing@4")
extern "C" long __fastcall Rotate(unsigned long x) { CHECK(x == g_seed); unsigned long result = g_draws++ ? g_later + g_draws - 2 : g_first; CHECK(x == (g_draws == 1 ? 1000 : g_draws == 2 ? g_first : result - 1) * 0x24A1 + 0x24DF); return result; }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Rotate@4")
extern "C" bool __fastcall Move(void* self) { CHECK(self == g_self); Log("move"); if (g_change) At<long>(g_self, 0x1C) = 0; return Good(); }
#pragma comment(linker, "/alternatename:?MoveToAppropriateDummy@CAIStateGroup_ApprenticeHero@@IAE_NXZ=@Move@4")
extern "C" bool __fastcall Legal(void* self, int, long kind) { CHECK(self == g_self && kind == At<long>(g_self, 0x1C)); Log("legal"); return Good(); }
#pragma comment(linker, "/alternatename:?IsDummyTypeLegal@CAIStateGroup_ApprenticeHero@@IAE_NJ@Z=@Legal@12")
extern "C" void* __fastcall MakePointer(void* self) { At<void*>(self, 4) = 0; return self; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
extern "C" void __fastcall SetItem(void* self, int, void* item) { At<void*>(self, 4) = item; }
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
extern "C" long __fastcall Look(void* self, int, long repeat, void* table, void* thing, long one, float fov) { CHECK(self == g_self && repeat == 1 && table != 0 && thing == g_other && one == 1 && fov == LookFov); Log("look"); return Good() ? 2 : 3; }
#pragma comment(linker, "/alternatename:?AIAction_LookAtThing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@$$CBVCThing@@@@JM@Z=@Look@28")
extern "C" long __fastcall Wander(void* self, int, long movement, void* building) { CHECK(self == g_self && movement == 3 && !building); Log("wander"); return Good() ? 2 : 1; }
#pragma comment(linker, "/alternatename:?AIAction_MinionWander@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EMovementType@@PAVCThingBuilding@@@Z=@Wander@16")
extern "C" void* __fastcall Assign(const char** self, int, const char* text) { *self = text; return self; }
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@Assign@12")
extern "C" bool __fastcall Differs(const char** self, int, const char* text) { return std::strcmp(*self, text) != 0; }
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=@Differs@12")
static void* g_action;
extern "C" void* __fastcall Play(void* self, int, void* creature, const char** name, bool flag) { CHECK(creature == g_thing && flag); Log("%s", *name); return g_action = self; }
#pragma comment(linker, "/alternatename:??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@_N@Z=@Play@20")
extern "C" void* __fastcall Reload(void* self, int, void* creature) { CHECK(creature == g_thing); Log("reload"); return g_action = self; }
#pragma comment(linker, "/alternatename:??0CCreatureAction_ReloadMissileWeapon@@QAE@AAVCThingCreatureBase@@@Z=@Reload@12")
extern "C" void* __fastcall Fire(void* self, int, void* creature, const void* at) { CHECK(creature == g_thing && at == g_other); Log("fire"); return g_action = self; }
#pragma comment(linker, "/alternatename:??0CCreatureAction_FireMissileWeapon@@QAE@AAVCThingCreatureBase@@PBVCThing@@@Z=@Fire@16")
extern "C" long __fastcall Perform(void* self, int, const void* action, bool flag) { CHECK(self == g_self && action == g_action && !flag); return Good() ? 2 : 3; }
#pragma comment(linker, "/alternatename:?AIAction_PerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@_N@Z=@Perform@16")
extern "C" void __fastcall PlayGone(void* self) { CHECK(self == g_action); Log("playgone"); }
#pragma comment(linker, "/alternatename:??1CCombatActionBase@@UAE@XZ=@PlayGone@4")
extern "C" void __fastcall FireGone(void* self) { CHECK(self == g_action); Log("firegone"); }
#pragma comment(linker, "/alternatename:??1CCreatureAction_FireMissileWeapon@@UAE@XZ=@FireGone@4")
extern "C" void __fastcall PointerGone(void* self) { CHECK(self == (char*)g_action + 0xA8); Log("pointer"); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerGone@4")
extern "C" void __fastcall ReloadGone(void* self) { CHECK(self == g_action); Log("reloadgone"); }
#pragma comment(linker, "/alternatename:??1CCreatureActionBase@@UAE@XZ=@ReloadGone@4")
static bool Practise(long& kind)                                              // writes down what has to be called until step g_failAt; is it done without a fault
{
    int i, count = g_first % 10 + 5; unsigned long draw = g_later; g_step = 0;
    if (kind == 0) Want("item:OBJECT_IRON_LONGSWORD:CARRY_SLOT_RIGHT_HAND "); if (kind == 1) Want("item:OBJECT_YEW_LONGBOW:CARRY_SLOT_LEFT_HAND ");
    Want("move "); if (g_change) kind = 0; if (!Good()) return false; Want("legal "); if (!Good()) return false;
    for (i = 0; i < count; ++i) {
        Want("look "); if (!Good()) return false;
        if (g_change) { Want("ST_TRAINEE_FIRE_BOW_LOAD playgone "); if (!Good()) return false; Want("ST_TRAINEE_FIRE_BOW_RELEASE playgone "); if (!Good()) return false; }
        else if (kind == 0) { Want("ST_TRAINEE_STRIKE_DUMMY playgone "); if (!Good()) return false; }
        if (kind == 1) { Want("reload pointer reloadgone "); if (!Good()) return false; Want("fire firegone "); if (!Good()) return false; }
        if (kind == 2) { Want("ST_TRAINEE_SPELLS playgone "); if (!Good()) return false; }
        if ((kind == 0 || kind == 2) && draw++ % 4 == 0) { Want("wander "); if (!Good()) return false; Want("move "); if (!Good()) return false; }
        Want("legal "); if (!Good()) return false;
    }
    return true;
}
static bool Try(long kind, unsigned long first, unsigned long later, int failAt)       // true: the practice went to its end
{
    bool good, result; long start = kind; g_first = first; g_later = later; g_failAt = failAt; g_want[0] = 0;
    Want("dummy "); good = Practise(kind); if (kind == 0) Want("destroy:CARRY_SLOT_RIGHT_HAND "); if (kind == 1) Want("destroy:CARRY_SLOT_LEFT_HAND ");
    Group(); At<long>(g_self, 0x1C) = start; g_dummy = true; g_step = g_draws = 0; g_seed = 1000;
    result = Row(g_self); EXPECT(g_want); CHECK(result == good); CHECK(g_strings == 0); return good;
}
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: GoToLibrary, tables and copies
#pragma comment(linker, "/alternatename:?AIAction_LookAtPos@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@JM@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_Never")
#pragma comment(linker, "/alternatename:?AIAction_MoveToPos@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@AA_NW4EMovementType@@_N4PBVCThing@@4M@Z=_Never")
#pragma comment(linker, "/alternatename:?GetBoundingInfo@CTCPhysicsBase@@QBEXAAVC3DVector@@AAM@Z=_Never")
#pragma comment(linker, "/alternatename:?GetObjectWithScriptName@CAIStateGroup_ApprenticeHero@@IAEPAVCThingGameObject@@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z=_Never")
#pragma comment(linker, "/alternatename:?g_LeaderboardInUse@@3_NA=_Never")
int main()
{
    long kind; int failAt; static const unsigned long firsts[4] = { 0, 10, 7, 0x80000001 };
    for (kind = 0; kind < 4; ++kind) { for (failAt = 1; !Try(kind, firsts[kind], kind, failAt); ++failAt) ; CHECK(failAt > 2 * 5 + 2); Try(kind, 9, 3, 0); Try(kind, 1, 4, 0); }
    g_change = true; for (failAt = 1; !Try(1, 0, 3, failAt); ++failAt) ; CHECK(failAt > 4 * 5 + 2); g_change = false;
    Try(-1, 0, 0, 0); Group(); g_dummy = false; g_draws = 0; CHECK(Row(g_self)); EXPECT("dummy nothing "); CHECK(g_draws == 0 && g_strings == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0092a8a0_TEST PASS\n");
    return 0;
}
