// Behaviour test for 0x00859EF0: CCombatActionBase::OnAnimationLoaded() -- what a combat action does when its animation is there
// Drawn cases: strikes and others; no target, a dead one, the fighter itself, another one; components of both; the animation with its own or the default parts; knock-down effects with and without camera points and theme. This test includes the source of the row, it does not link the object of the row: that calls a function of an unnamed namespace, whose symbol changes with the path.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include "00859ef0.cpp"
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[8192]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { if (++g_fails < 20) printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
#pragma warning(disable: 4101 4035)
static void LogF(const char* format, ...) { char line[400]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); if (strlen(g_log) + strlen(line) + 2 < sizeof g_log) Log(line); }
struct Text { char Chars[120]; }; static int g_strings;                   // the text object behind a CCharString; how many CCharStrings live
static void NewText(Text** self, const char* text) { Text* t = (Text*)malloc(sizeof(Text)); strcpy(t->Chars, text); *self = t; ++g_strings; }
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); NewText(self, text); return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); free(*self); *self = 0; --g_strings; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static void* g_defTable[16]; static char g_defs[3][0xC0]; static long g_others;   // definitions by number; what others hold of each
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void __fastcall DeleteDefinition(void* d) { LogF("gone%d", ((char*)d - g_defs[0]) / 0xC0); }
static void SetDefinitions(long others)
{
    int i; g_others = others; for (i = 0; i < 16; ++i) g_defTable[i] = (void*)Wrong; g_defTable[1] = (void*)DeleteDefinition; memset(g_defs, 0, sizeof g_defs);
    for (i = 0; i < 3; ++i) { At<void*>(g_defs[i], 0) = g_defTable; At<long>(g_defs[i], 4) = others; }
}
static bool DefinitionsFree() { for (int i = 0; i < 3; ++i) if (At<long>(g_defs[i], 4) != g_others) return false; return true; }

static char g_want[8192]; static void Want(const char* format, ...) { char line[400]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); strcat(g_want, line); strcat(g_want, " "); }

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?OnAnimationLoaded@CCombatActionBase@@MAEXXZ")
struct Pointer { void* Table; char* Item; }; struct Pair { long Type; void* Object; };
static void* g_selfTable[80]; static void* g_tables[4][80]; static char g_self[0x100], g_manager[8], g_worldObject[0x40], g_cameraManager[8], g_environment[8], g_search[8]; static void* g_camera[1]; static unsigned long g_worldSeed;
static char g_actors[2][0xA0]; static float g_places[2][3]; static Pair g_components[2][4]; static char g_physics[8]; static bool g_strike, g_face; static float g_angle; static char g_flourish[0x20], g_ability[0x70];
static char g_marks[4][0xA0]; static int g_random, g_pointers; struct ListNode { ListNode *Next, *Prev; void* Value; }; static ListNode g_list[7]; static ListNode* g_listHead = g_list;
static int Who(const void* thing) { return thing == g_actors[0] ? 0 : thing == g_actors[1] ? 1 : thing >= g_marks[0] && thing < g_marks[4] ? 2 + ((char*)thing - g_marks[0]) / 0xA0 : 9; }
static bool __fastcall IsStrike(void* self) { CHECK(self == g_self); return g_strike; }
static bool __fastcall IsToFace(void* self) { CHECK(self == g_self); return g_face; }
static long __fastcall AnimationIndex(void* self) { CHECK(self == g_self); return 321; }
static void __fastcall SetAngle(void* physics, void*, float angle) { CHECK(physics == g_physics); g_angle = angle; Log("turn"); }
static void __fastcall GetCameraManager(void* camera, void*, void** result) { CHECK(camera == g_camera); *result = g_cameraManager; }
extern "C" void __fastcall SetupStrikes(void* self) { CHECK(self == g_self); Log("strikes"); }
extern "C" void __fastcall SetupInterrupts(void* self) { CHECK(self == g_self); Log("interrupts"); }
extern "C" void __fastcall InitTimes(void* self) { LogF("times%d", At<long>(self, 0x14)); }
extern "C" void __fastcall UpdateFacing(void* self) { CHECK(self == g_self); Log("facing"); }
extern "C" void* __fastcall GetItem(const Pointer* pointer) { return pointer->Item; }
extern "C" void __fastcall FreePointer(Pointer*) { --g_pointers; }
extern "C" void* __fastcall MakePointer(Pointer* self, void*, void* item) { self->Item = (char*)item; ++g_pointers; return self; }
extern "C" void* __fastcall AssignPointer(Pointer* self, void*, const Pointer* from) { CHECK((char*)self == g_self + 0xB0); self->Item = from->Item; Log("point"); return self; }
extern "C" void __fastcall Notify(void* part, void*, void* attacker) { CHECK(part == g_components[1][1].Object); LogF("hit%d", Who(attacker)); }
extern "C" void __fastcall LastHand(void* thing, void*, long hand) { LogF("hand%d-%d", Who(thing), hand); }
extern "C" void __fastcall CountStrike(void* boss) { LogF("strike%d", *(long*)boss); }
extern "C" void __fastcall ResetCombo(void* combat) { LogF("combo%d", *(long*)combat); }
extern "C" void* __fastcall GetPlace(void* thing) { return g_places[Who(thing) & 1]; }
extern "C" void __fastcall RemovePart(void* thing, void*, long type) { CHECK(type == 0x100); LogF("remove%d", Who(thing)); }
extern "C" void* __fastcall AddPart(void* thing, void*, Text** name, bool initialise, void* parameters) { CHECK(initialise && !parameters); LogF("add%d-%s", Who(thing), (*name)->Chars); return g_flourish; }
extern "C" void __fastcall Attacker(void* target, void*, void* attacker) { CHECK(target == g_flourish); LogF("attacker%d", Who(attacker)); }
extern "C" void* __fastcall GetManager(void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void* __fastcall GetTheWorld(void* self) { CHECK(self == g_self); return g_worldObject; }
extern "C" void* __fastcall GetSearch(void* self) { CHECK(self == g_self); return g_search; }
extern "C" void* __fastcall GetList(void* search) { CHECK(search == g_search); return &g_listHead; }
extern "C" void* __fastcall GetSeed(void* world) { CHECK(world == g_worldObject); return &g_worldSeed; }
extern "C" unsigned long __fastcall Random(unsigned long count, unsigned long* seed) { CHECK(seed == &g_worldSeed); LogF("random%d", count); return g_random % count; }
extern "C" void** __fastcall FindDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager); LogF("find%d", index); *result = g_defs[0]; ++At<long>(g_defs[0], 4); return result; }
extern "C" void __fastcall Theme(void* environment, void*, long channel, long theme, float time) { CHECK(environment == g_environment && channel == 2); LogF("theme%d-%d", theme, (int)time); }
extern "C" void* __fastcall MakeSpline(void* self, void*, long a, long b) { CHECK(a == 0 && b == -1); memset(self, 0, 0x64); Log("spline"); return self; }
extern "C" void __fastcall CameraPoint(void* spline, void*, void* thing) { LogF("camera%d", Who(thing)); }
extern "C" void __fastcall Origin(void* spline, void*, void* thing) { LogF("origin%d", Who(thing)); }
extern "C" void* __fastcall MakeCounted(void** self, void*, void* item) { self[0] = item; self[1] = 0; return self; }
extern "C" void __fastcall SetMode(void* manager, void*, void* item, void* counter, bool on) { CHECK(manager == g_cameraManager && on && item && !counter); Log("mode"); free(item); }
extern "C" { Pair* g_defaults[4]; }
namespace { bool CThingFilter_IsValidCombatSpline::operator()(const CThing& thing) const { CHECK(AnimIndex == 321 && (char*)Thing == g_actors[0]); return ((const char*)&thing)[0x98] != 0; } }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreePointer@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?SetupCombatInterrupts@CCombatActionBase@@IAEXXZ=@SetupInterrupts@4")
#pragma comment(linker, "/alternatename:?SetupCombatStrikeEvents@CCombatActionBase@@IAEXXZ=@SetupStrikes@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@FindDefinition@16")
#pragma comment(linker, "/alternatename:?RegisteredComponentDefaults@CAnimationEntry@@2V?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@A=_g_defaults")
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@GetList@4")
#pragma comment(linker, "/alternatename:?TransitionToThemeAllChannels@CEnvironment@@QAEXJJM@Z=@Theme@20")
#pragma comment(linker, "/alternatename:??4?$CIntelligentPointer@$$CBVCThing@@@@QAEAAV0@ABV0@@Z=@AssignPointer@12")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@PBVCThing@@@Z=@MakePointer@12")
#pragma comment(linker, "/alternatename:?SetGameScriptedCameraMode@CGameCameraManager@@QAEXV?$CCountedPointer@VCScriptModuleBase@NCameraModes@@@@_N@Z=@SetMode@20")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCScriptModuleBase@NCameraModes@@@@QAE@PAVCScriptModuleBase@NCameraModes@@@Z=@MakeCounted@12")
#pragma comment(linker, "/alternatename:?SetPThingOrigin@CScriptModuleBase@NCameraModes@@QAEXABVCThing@@@Z=@Origin@12")
#pragma comment(linker, "/alternatename:?SetPCameraPoint@CScriptModuleBase@NCameraModes@@QAEXAAVCThing@@@Z=@CameraPoint@12")
#pragma comment(linker, "/alternatename:??0CScriptModuleSpline@NCameraModes@@QAE@JJ@Z=@MakeSpline@16")
#pragma comment(linker, "/alternatename:?GFRandom@@YIKKPAK@Z=@Random@8")
#pragma comment(linker, "/alternatename:?GetWorldSeed@CWorld@@QBEPAKXZ=@GetSeed@4")
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CCreatureActionBase@@IBEABVCThingSearchTools@@XZ=@GetSearch@4")
#pragma comment(linker, "/alternatename:?GetWorld@CCreatureActionBase@@IAEAAVCWorld@@XZ=@GetTheWorld@4")
#pragma comment(linker, "/alternatename:?PeekDefinitionManager@CCreatureActionBase@@IBEABVCGameDefinitionManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?SetAttacker@CTCFlourishTarget@@QAEXABVCThing@@@Z=@Attacker@12")
#pragma comment(linker, "/alternatename:?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z=@AddPart@20")
#pragma comment(linker, "/alternatename:?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z=@RemovePart@12")
#pragma comment(linker, "/alternatename:?UpdateFacingDirection@CCombatActionBase@@IAEXXZ=@UpdateFacing@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPlace@4")
#pragma comment(linker, "/alternatename:?ResetComboChainPos@CTCCombat@@QAEXXZ=@ResetCombo@4")
#pragma comment(linker, "/alternatename:?IncrementStrikesSinceHitHero@CTCBoss@@QAEXXZ=@CountStrike@4")
#pragma comment(linker, "/alternatename:?SetLastActionHandedness@CThingCreatureBase@@QAEXW4ECombatAnimationHandedness@@@Z=@LastHand@12")
#pragma comment(linker, "/alternatename:?SetHitNotification@CTCCreatureHitNotification@@QAEXABVCThing@@@Z=@Notify@12")
#pragma comment(linker, "/alternatename:?InitialiseActionTimes@CCombatActionBase@@IAEXXZ=@InitTimes@4")
static void Lookup()                                                       // the copy of GetDef<CMeleeCombatKnockdownEffects>(index, out) that the row uses, with an empty handle, one of another definition, one of the same
{
    for (int i = 0; i < 6; ++i) {
        SetDefinitions(i & 1); int kind = i >> 1; char* before = kind == 0 ? 0 : kind == 1 ? g_defs[2] : g_defs[0]; if (before) ++At<long>(before, 4); void* out = before; ((CDefinitionManager*)g_manager)->GetDef(77, (CDefPointer<const CMeleeCombatKnockdownEffects>*)&out);
        CHECK(out == g_defs[0]); EXPECT(kind == 1 && !g_others ? "find77 gone2 " : "find77 "); --At<long>(out, 4); CHECK(DefinitionsFree());
    }
}
static unsigned g_drawSeed = 4711; static int Draw(int count) { g_drawSeed = g_drawSeed * 1103515245 + 12345; return (int)((g_drawSeed >> 16 & 0x7FFF) % count); }
static void SetParts(int k, const int* types, int count, long* objects)     // the components of a thing: the bits and the sorted list
{
    char* t = g_actors[k]; At<Pair*>(t, 0x44) = g_components[k]; At<Pair*>(t, 0x48) = g_components[k] + count; for (int i = 0; i < count; ++i) { g_components[k][i].Type = types[i]; g_components[k][i].Object = objects + i; At<unsigned>(t, 0x20 + types[i] / 32 * 4) |= 1u << types[i] % 32; }
}
int main()
{
    int i, k; for (i = 0; i < 80; ++i) { g_selfTable[i] = (void*)Wrong; g_tables[0][i] = g_tables[1][i] = (void*)Wrong; } g_selfTable[15] = (void*)IsStrike; g_selfTable[74] = (void*)IsToFace; g_selfTable[7] = (void*)AnimationIndex; g_tables[0][66] = (void*)SetAngle; g_tables[1][9] = (void*)GetCameraManager;
    Lookup(); g_camera[0] = g_tables[1]; At<void*>(g_physics, 0) = g_tables[0]; At<void*>(g_worldObject, 0x34) = g_camera; At<void*>(g_worldObject, 0x18) = g_environment;
    static char hands[3][0x10], misc[2][0x10]; for (i = 0; i < 3; ++i) At<long>(hands[i], 0xC) = 7 + i; misc[1][9] = 1; At<long>(g_ability, 4) = 100;
    for (k = 0; k < 20000; ++k) {
        SetDefinitions(Draw(2)); memset(g_actors, 0, sizeof g_actors); memset(g_self, 0, sizeof g_self); memset(g_flourish, 0, sizeof g_flourish); memset(g_marks, 0, sizeof g_marks);
        bool events = Draw(2) != 0, perform = Draw(2) != 0; ListNode event, head; head.Next = events ? &event : &head; At<void*>(g_self, 0xBC) = &head; g_self[0xDE] = perform; At<long>(g_self, 0x14) = 55; At<void*>(g_self, 0) = g_selfTable; g_strike = Draw(2) != 0; g_face = Draw(2) != 0;
        int target = Draw(4); target = target == 3 ? -1 : target ? 1 : 0; bool alive = Draw(4) != 0; At<char*>(g_self, 0xC) = g_actors[0]; At<char*>(g_self, 0xAC) = target < 0 ? 0 : g_actors[target]; for (i = 0; i < 2; ++i) { At<void*>(g_actors[i], 0x60) = g_physics; g_actors[i][0x91] = (char)(alive ? 0xFE : 1); }
        static long parts[2][3] = { { 30, 173, 146 }, { 9, 205, 210 } }; int own[3], n = 0; bool combat = Draw(2) != 0, boss = Draw(2) != 0, bullet = Draw(3) == 0; if (combat) own[n++] = 0x30; if (bullet) own[n++] = 0x92; if (boss) own[n++] = 0xAD; SetParts(0, own, n, parts[0]); for (i = 0; i < n; ++i) parts[0][i] = own[i];
        bool notes = Draw(2) != 0; int other[3] = { 9, 0xCD, 0xD2 }, less[2] = { 9, 0xD2 }; SetParts(1, notes ? other : less, notes ? 3 : 2, parts[1]);
        for (i = 0; i < 2; ++i) { g_places[i][0] = (float)(Draw(9) - 4); g_places[i][1] = (float)(Draw(9) - 4); g_places[i][2] = 3; }
        // the animation: its own components, or the defaults
        static char entry[0x20], map[0x18]; static Pair mine[2], defaults[3]; bool hasMap = Draw(3) != 0, hasHand = Draw(2) != 0, hasMisc = Draw(2) != 0; int down = Draw(3) != 0, defaultDown = Draw(2), m = 0; const long MISC = ANIM_COMPONENT_COMBAT_MISC, HAND = ANIM_COMPONENT_COMBAT_HANDEDNESS;
        defaults[0].Type = MISC < HAND ? MISC : HAND; defaults[1].Type = MISC < HAND ? HAND : MISC; for (i = 0; i < 2; ++i) defaults[i].Object = defaults[i].Type == HAND ? hands[2] : misc[defaultDown]; g_defaults[0] = defaults; g_defaults[1] = defaults + 2;
        for (i = 0; i < 2; ++i) if (defaults[i].Type == HAND ? hasHand : hasMisc) { mine[m].Type = defaults[i].Type; mine[m++].Object = defaults[i].Type == HAND ? hands[1] : misc[down]; } At<Pair*>(map, 8) = mine; At<Pair*>(map, 12) = mine + m; At<void*>(entry, 0xC) = hasMap ? map : 0; At<void*>(g_self, 0x74) = entry;
        int hand = hasMap && hasHand ? 8 : 9; if (!(hasMap && hasMisc)) down = defaultDown;
        // the ability and its effects; the camera points
        int effects = Draw(4); if (!effects) effects = -1; bool ability = Draw(4) != 0, pan = Draw(4) != 0; At<void*>(g_self, 0xB8) = ability ? g_ability : 0; At<long>(g_ability, 0x60) = effects; g_defs[0][0x51] = pan; int theme = Draw(3) - 1; At<long>(g_defs[0], 0x4C) = theme; At<long>(g_defs[0], 0x3C) = 25;
        int marks = Draw(5), good[4], found = 0; for (i = 0; i <= marks; ++i) { g_list[i].Next = g_list + (i == marks ? 0 : i + 1); if (i) g_list[i].Value = g_marks[i - 1]; } for (i = 0; i < marks; ++i) { static const unsigned char state[8] = { 12, 12, 12, 0xDE, 4, 8, 13, 0x2C }; int s = Draw(8); bool wanted = Draw(4) != 0; g_marks[i][0x91] = (char)state[s]; g_marks[i][0x98] = wanted; if (s < 4 && wanted) good[found++] = 2 + i; } g_random = Draw(50);
        // what has to happen
        g_want[0] = 0; bool living = target >= 0 && alive; Want("strikes interrupts times%d", events && !perform ? -1 : 55); if (g_strike && living && target == 1 && notes) Want("hit0"); Want("hand0-%d", hand); if (g_strike ? boss : combat) Want(g_strike ? "strike173" : "combo48");
        float angle = -5; if (g_face && living && target == 1) { Want("turn"); angle = (float)(atan2(g_places[1][0] - g_places[0][0], g_places[1][1] - g_places[0][1]) / 6.283185307179586); if (angle < 0) angle += 1; } Want("facing"); int point = -1;
        if (down) {
            if (living) Want("remove%d add%d-CTCFlourishTarget attacker0", target, target);
            if (ability && effects >= 0) {
                Want("find%d", effects); if (pan && !bullet && found && living) { point = good[g_random % found]; Want("random%d spline camera%d origin0 mode point", found, point); } if (theme > 0) Want("theme%d-25", theme); if (!g_others) Want("gone0");
            }
        }
        g_angle = -5; Function(g_self); EXPECT(g_want); CHECK(fabs(g_angle - angle) < 0.0001); CHECK(At<char*>(g_self, 0xB4) == (point < 0 ? 0 : g_marks[point - 2])); CHECK(g_flourish[0x14] == (point >= 0) && g_flourish[0x15] == (point >= 0)); CHECK(DefinitionsFree() && g_strings == 0 && g_pointers == 0 && At<long>(g_ability, 4) == 100); if (g_fails > 6) break;
    }
    g_defaults[0] = g_defaults[1] = 0;
    printf(g_fails ? "00859ef0_TEST FAIL\n" : "00859ef0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
