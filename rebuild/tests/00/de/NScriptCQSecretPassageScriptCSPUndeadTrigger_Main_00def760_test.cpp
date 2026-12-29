// Behaviour test for 0x00DEF760 CSP_UndeadTrigger::Main, linked with the row's own object: the spawned door function (once), the wait for the hero, one undead soldier for
// each spawn point with its target, the blocked doors, the wait for their end and the removal of the trigger; and the way out at each question whether the thread ends.
#pragma comment(linker, "/alternatename:@Row@8=?Main@CSP_UndeadTrigger@CQ_SecretPassageScript@NScript@@EAEXXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@PlusText@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=@Plus@12")
#pragma comment(linker, "/alternatename:??0CSpawnedFuncBase@@QAE@ABVCCharString@@K@Z=@SpawnNew@16")
#pragma comment(linker, "/alternatename:?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z=@AddSpawned@16")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=@Distance@12")
#pragma comment(linker, "/alternatename:?AreAllThingsInVectorDead@@YI_NABV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@@Z=@AllDead@4")
#pragma comment(linker, "/alternatename:??1CScriptThing@@UAE@XZ=@ThingEnd@8")
#pragma comment(linker, "/alternatename:?SwitchDoorsOnAndOff@CQ_SecretPassageScript@NScript@@QAEXXZ=@SwitchDoors@8")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Terminating@8")
// Never called here: the rest of what the object names.
#pragma comment(linker, "/alternatename:??1CSuspendableProcessMicrothread@@MAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnInterrupted@CSpawnedFuncBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CSpawnedFuncBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Restart@CSuspendableProcessMicrothread@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SuspendSuspendableProcess@CSuspendableProcessMicrothread@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?RunSuspendableProcess@CSuspendableProcessMicrothread@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CSpawnedFunc@VCQ_SecretPassageScript@NScript@@@@UAEPAXI@Z=_Unexpected")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
static char g_log[4000]; static int g_live = 0;                             // the order of the calls, and the strings that are alive
static void Log(const char* what) { if (strlen(g_log) + strlen(what) < sizeof(g_log) - 2) strcat(g_log, what); }
static SText g_pool[400]; static int g_used = 0;
static SText* Make(const char* chars) { SText* t = &g_pool[g_used < 399 ? g_used++ : 399]; Text(*t, chars); return t; }
extern "C" SText** __fastcall StringNew(SText** self, int) { ++g_live; *self = 0; return self; }                                  // 0x0099E4B0
extern "C" SText** __fastcall StringText(SText** self, int, const char* chars, long length) { NEED(length == -1); ++g_live; *self = Make(chars); return self; }   // 0x0099EBF0
extern "C" SText** __fastcall StringCopy(SText** self, int, SText* const* other) { ++g_live; *self = *other; return self; }       // 0x0099EC30
extern "C" SText** __fastcall StringAssign(SText** self, int, SText* const* other) { *self = *other; return self; }               // 0x0099EFB0
extern "C" void __fastcall StringEnd(SText** self, int) { --g_live; *self = 0; }                                                 // 0x0099EAE0
static const char* Chars(SText* t) { return t ? t->Chars : "(none)"; }
static void Expect(const char* log, int line) { if (strcmp(g_log, log) != 0 && !g_line) { printf("log %s\nnot %s\n", g_log, log); g_line = line; } if (g_live != 0 && !g_line) { printf("live %d\n", g_live); g_line = line; } g_log[0] = 0; g_live = 0; }
struct SInfo { unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };                 // CCPPointerInfo
struct SThing { void** Slots; void* Data; SInfo* Info; };                                                   // CScriptThing, 12 bytes
struct SGame { void** Slots; };                                                                             // CGameScriptInterface
static void* g_gameSlots[918]; static void* g_thingSlots[79]; static SGame g_game = { g_gameSlots };
static void Slots() { int i; for (i = 0; i < 918; ++i) g_gameSlots[i] = (void*)Unexpected; for (i = 0; i < 79; ++i) g_thingSlots[i] = (void*)Unexpected; }
struct SVector { SThing* First; SThing* Last; SThing* End; };
struct SQuest { unsigned char Base[0x4c]; bool DoorsBlocked, DoorsBeingDone; unsigned char Rest[6]; };
struct STrigger { void* Slots; SGame* Game; SThing Me; SQuest* ParentClass; void* PMasterData; SVector UndeadVec; SThing TempCreature; };   // 0x34 bytes
struct SSpawned { void** Slots; unsigned char Body[0x30]; void* Func; void* Class; };                      // CSpawnedFunc: 0x34 bytes of base, the function, the object
static STrigger g_trigger; static SQuest g_quest; static SThing g_hero; static SThing g_vector[3];
static SInfo g_old[4], g_made[3]; static char g_point[4], g_creature[3]; static float g_pos[3][3];
static int g_questions, g_endAt, g_far, g_alive, g_creates; static const char* g_data[3];
extern "C" bool __fastcall Terminating(void* self, int) { NEED(self == &g_trigger); Log("?"); return ++g_questions >= g_endAt; }
extern "C" SText** __fastcall PlusText(SText** result, const char* left, SText* const* right) { char b[200]; sprintf(b, "%s%s", left, Chars(*right)); ++g_live; *result = Make(strdup(b)); return result; }
extern "C" SText** __fastcall Plus(SText** result, SText* const* left, SText* const* right) { char b[200]; sprintf(b, "%s%s", Chars(*left), Chars(*right)); ++g_live; *result = Make(strdup(b)); return result; }
extern "C" void* __fastcall SpawnNew(SSpawned* self, int, SText* const* name, unsigned long id) { NEED(id == 0); Log("spawn "); Log(Chars(*name)); return self; }
extern "C" void __fastcall SwitchDoors(void* self, int) { NEED(self == &g_quest); Log("(doors)"); }
extern "C" void __fastcall AddSpawned(void* self, int, SSpawned* spawned, SText* const* region)
{
    NEED(self == &g_quest && strcmp(Chars(*region), "") == 0 && spawned->Class == &g_quest && !g_quest.DoorsBeingDone);
    ((void (__fastcall*)(void*, int))spawned->Slots[4])(spawned, 0);        // what the thread will run
    operator delete(spawned); Log(" ");
}
extern "C" bool __fastcall Distance(SThing* a, SThing* b, float distance) { NEED(a == &g_trigger.Me && b == &g_hero && distance == 2.5f); Log("d"); return g_far-- <= 0; }
extern "C" bool __fastcall AllDead(SVector* v) { NEED(v == &g_trigger.UndeadVec); Log("a"); return g_alive-- <= 0; }
extern "C" void __fastcall ThingEnd(SThing* self, int) { if (self->Info) --self->Info->RefCount; }
static void __fastcall NewFrame(void* self, int) { NEED(self == &g_game); Log("f"); }
static SThing* __fastcall GetHero(void* self, int) { NEED(self == &g_game); return &g_hero; }
static SText** __fastcall GetDataString(SThing* self, int, SText** result) { int i = (int)(self - g_vector); const char* text = self == &g_trigger.Me ? "7" : i >= 0 && i < 3 ? g_data[i] : "wrong"; ++g_live; *result = text ? Make(text) : 0; return result; }
static float* __fastcall GetPos(SThing* self, int) { int i = (int)(self - g_vector); NEED(i >= 0 && i < 3); return g_pos[i]; }
static long __fastcall GetAllThings(void* self, int, SText* const* name, SVector* things) { NEED(self == &g_game && things == &g_trigger.UndeadVec); Log("all "); Log(Chars(*name)); things->First = g_vector; things->Last = things->End = g_vector + 3; return 3; }
static SThing* __fastcall CreateCreature(void* self, int, SThing* result, SText* const* def, float* pos, SText* const* name, bool a)
{
    NEED(self == &g_game && g_creates < 3 && pos == g_pos[g_creates] && a && strcmp(Chars(*def), "CREATURE_OK_UNDEAD_SOLDIER_SWORD") == 0 && strcmp(Chars(*name), "EnemySeekingHero") == 0);
    Log("c"); result->Slots = g_thingSlots; result->Data = &g_creature[g_creates]; result->Info = &g_made[g_creates]; g_made[g_creates++].RefCount = 1; return result;
}
static void __fastcall BestTarget(void* self, int, SThing* t, SThing* target) { NEED(self == &g_game && t == &g_trigger.TempCreature && t->Data == &g_creature[g_creates - 1] && target == &g_hero); Log("t"); }
static void __fastcall RemoveThing(void* self, int, SThing* t, bool a, bool b) { NEED(self == &g_game && t == &g_trigger.Me && !a && b && !g_quest.DoorsBlocked); Log("remove"); }
extern "C" void __fastcall Row(STrigger* self, int);
static void Try(bool doors, int endAt, const char* log, int made, bool blocked, int line)
{
    int i; memset(&g_quest, 0, sizeof(g_quest)); g_quest.DoorsBeingDone = doors; memset(&g_trigger, 0, sizeof(g_trigger)); g_questions = g_creates = 0; g_endAt = endAt; g_far = 1; g_alive = 1; g_used = 0;
    for (i = 0; i < 4; ++i) { g_old[i].RefCount = 5; g_old[i].DeleteFunc = (void (__fastcall*)(void*))Unexpected; }
    for (i = 0; i < 3; ++i) { g_vector[i].Slots = g_thingSlots; g_vector[i].Data = &g_point[i]; g_vector[i].Info = &g_old[i]; }
    g_trigger.Game = &g_game; g_trigger.Me.Slots = g_thingSlots; g_trigger.ParentClass = &g_quest; g_trigger.TempCreature.Slots = g_thingSlots; g_trigger.TempCreature.Data = &g_point[3]; g_trigger.TempCreature.Info = &g_old[3];
    Row(&g_trigger, 0); Expect(log, line);
    bool good = g_creates == made && g_quest.DoorsBlocked == blocked && g_quest.DoorsBeingDone == (doors || endAt > 1);
    for (i = 0; i < 3; ++i) if (i < made) {     // the creature stands in the vector, and the last one in TempCreature too
        bool stands = g_vector[i].Info == &g_made[i]; good = good && (stands ? g_vector[i].Data == &g_creature[i] && g_old[i].RefCount == 4 : i == made - 1 && g_old[i].RefCount == 5);
        good = good && g_made[i].RefCount == (unsigned long)((stands ? 1 : 0) + (i == made - 1 ? 1 : 0));
    } else good = good && g_vector[i].Info == &g_old[i] && g_old[i].RefCount == 5;
    good = good && (made ? g_trigger.TempCreature.Info == &g_made[made - 1] && g_trigger.TempCreature.Data == &g_creature[made - 1] && g_old[3].RefCount == 4 : g_trigger.TempCreature.Info == &g_old[3] && g_old[3].RefCount == 5);
    if (!good && !g_line) { printf("line %d made %d blocked %d\n", line, g_creates, g_quest.DoorsBlocked); g_line = line; }
}
int main()
{
    Slots(); g_thingSlots[3] = (void*)GetDataString; g_thingSlots[6] = (void*)GetPos; g_gameSlots[7] = (void*)NewFrame; g_gameSlots[70] = (void*)GetHero; g_gameSlots[75] = (void*)GetAllThings;
    g_gameSlots[91] = (void*)CreateCreature; g_gameSlots[108] = (void*)RemoveThing; g_gameSlots[451] = (void*)BestTarget;
    g_data[0] = "x"; g_data[1] = "BlockADoor"; g_data[2] = 0;
#define DOORS "?spawn ParentClass.SwitchDoorsOnAndOff(doors) "
#define ALL "all SP_UndeadSpawnPoint7"
    Try(false, 1, "?", 0, false, __LINE__);
    Try(false, 2, DOORS "df?", 0, false, __LINE__);
    Try(false, 3, DOORS "df?d?", 0, false, __LINE__);
    Try(false, 4, DOORS "df?d?" ALL "?", 0, false, __LINE__);
    Try(false, 5, DOORS "df?d?" ALL "?ct?", 1, false, __LINE__);
    Try(false, 6, DOORS "df?d?" ALL "?ct?ct?", 2, false, __LINE__);         // the end before the doors are blocked: the second creature is not in the vector
    Try(false, 7, DOORS "df?d?" ALL "?ct?ct??", 2, true, __LINE__);
    Try(false, 8, DOORS "df?d?" ALL "?ct?ct??ct?", 3, true, __LINE__);
    Try(false, 9, DOORS "df?d?" ALL "?ct?ct??ct?af?", 3, true, __LINE__);
    Try(false, 10, DOORS "df?d?" ALL "?ct?ct??ct?af?a?", 3, true, __LINE__);
    Try(false, 99, DOORS "df?d?" ALL "?ct?ct??ct?af?a?remove", 3, false, __LINE__);
    Try(true, 99, "df?d?" ALL "?ct?ct??ct?af?a?remove", 3, false, __LINE__);   // the doors are being done: no second spawn
    return Done("00def760_TEST PASS");
}
