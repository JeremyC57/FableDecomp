// Behaviour test for 0x00EFC500: CPersonalScript_AardvarkScript::Main() -- takes the thing DEMON under control, lets it say one line under a paused movie and gives it back
// Runs the function from the row's object: control after 0 to 3 frames, alive or not, a line of 0 to 3 frames, and the thread ending at each point where it asks.
// The movie and the handle are constructed and ended once on every path, the pause is taken back before, and every text, thing and counted block is given back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails, g_runs;
static void Fail(int line, const char* what) { if (++g_fails < 20) printf("line %d, run %d: %s\n", line, g_runs, what); }
#define CHECK(c) do { if (!(c)) Fail(__LINE__, #c); } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_log[4096], g_want[4096];
static void Add(char* log, const char* what) { strcat(log, what); strcat(log, " "); }
static void Log(const char* what) { Add(g_log, what); }
static void Want(const char* what) { Add(g_want, what); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what no path of the function uses
static void __fastcall Wrong(void*) { printf("unexpected virtual call\n"); exit(1); }

// the world: how far the script around the function has come. The function's run and the model's run each have one.
struct World { int frames, asked, starts, left; };
static World g_run, g_model;
static int g_terminate, g_busy, g_startsNeeded; static float g_health; static bool g_talked;
static void* g_table[1024]; static void* g_things_table[79]; static void* g_handle_table[64]; static void* g_game[2]; static void* g_hero[3]; static char g_self[0x60], g_parent[0x140];
static int g_strings, g_things, g_blocks, g_bases, g_movies, g_paused; static void* g_live[4]; static void* g_movie;
extern "C" bool __fastcall Terminating(const void* self) { CHECK(self == g_self); return g_run.asked++ == g_terminate; }
static void Tick(World& w) { if (w.left > 0) --w.left; else ++w.frames; }                                    // a frame either belongs to the line or moves the world on

// strings: a text on the heap; every constructor needs its destructor
struct Text { char* p; };
extern "C" Text* __fastcall TextNew(Text* t, void*, const char* s, long length) { CHECK(length == -1); ++g_strings; t->p = (char*)malloc(strlen(s) + 1); strcpy(t->p, s); return t; }
extern "C" void __fastcall TextEnd(Text* t) { --g_strings; free(t->p); t->p = 0; }

// counted blocks: a thing or a handle that somebody holds; the last holder runs Delete on its data and frees the block
struct Count { long Refs; void (__fastcall* Delete)(void*); void* Data; };
struct Thing { void* table; void* data; Count* info; };
static void __fastcall Deleted(void* data) { CHECK(data == (void*)g_parent); --g_blocks; }
static Count* NewCount() { Count* c = (Count*)operator new(sizeof(Count)); c->Refs = 1; c->Delete = Deleted; c->Data = g_parent; ++g_blocks; return c; }
static Thing* Give(Thing* result, const char* name) { ++g_things; result->table = g_things_table; result->data = (void*)name; result->info = NewCount(); return result; }
static bool IsThing(const void* t, const char* name) { return ((const Thing*)t)->data == (void*)name; }
extern "C" void __fastcall ClassEnd(void* thing) { CHECK(!At<void*>(thing, 4) && !At<void*>(thing, 8)); --g_things; }   // ~CBaseClass: the last step of a thing's destructor

// objects with a base of their own (movie, handle): each is constructed and ended exactly once
extern "C" void* __fastcall BaseNew(void* object)
{
    int free = -1; for (int i = 0; i < 4; ++i) { CHECK(g_live[i] != object); if (!g_live[i]) free = i; }
    CHECK(free >= 0); if (free >= 0) g_live[free] = object; ++g_bases; return object;
}
extern "C" void __fastcall BaseEnd(void* object)
{
    int i = 0; while (i < 4 && g_live[i] != object) ++i; CHECK(i < 4 && !At<void*>(object, 8) && !At<void*>(object, 0xC)); if (i < 4) g_live[i] = 0; --g_bases;
    if (object == g_movie) { g_movie = 0; ++g_movies; Log("end-movie"); }
}

// the game and the handle
static bool IsHandle(void* h); static bool IsSubject(const void* t); static void Flags();
static const char* const TALKER = "talker"; static long g_method;
static bool IsHero(const void* t) { return t == g_hero; }
static void* __fastcall Hero(void* game) { CHECK(game == g_game); return g_hero; }
static void __fastcall NewFrame(void* game) { CHECK(game == g_game); Tick(g_run); Flags(); Log("frame"); }
static void __fastcall Start(void* game, void*, const Text* name, void* movie)
{
    CHECK(game == g_game && !name->p[0] && !g_movie && g_paused == 0 && !At<void*>(movie, 8) && !At<void*>(movie, 0xC));
    g_movie = movie; At<Count*>(movie, 0xC) = NewCount(); At<void*>(movie, 8) = g_parent; Log("movie");
}
static void __fastcall Pause(void* game, void*, bool on) { CHECK(game == g_game && g_movie); g_paused += on ? 1 : -1; Log(on ? "pause" : "go-on"); }
static float __fastcall Health(void* game, void*, const void* thing) { CHECK(game == g_game && IsThing(thing, TALKER)); return g_health; }
extern "C" void* __fastcall ScriptThing(void* handle, void*, Thing* result) { CHECK(IsHandle(handle)); return Give(result, TALKER); }
extern "C" void __fastcall Speak(void* handle, void*, const void* listener, const char* text, long method, bool a, bool b, bool c)
{
    CHECK(IsHandle(handle) && IsHero(listener) && method == g_method && !a && b && !c && g_paused == 1); Log("speak"); Log(text); g_run.left = g_busy;
}
extern "C" bool __fastcall Performing(void* handle) { CHECK(IsHandle(handle)); return g_run.left > 0; }
static void Hold(void* handle) { At<void*>(handle, 8) = g_parent; At<Count*>(handle, 0xC) = NewCount(); }
static void LetGo(void* handle) { Count* c = At<Count*>(handle, 0xC); if (c && --c->Refs == 0) { c->Delete(c->Data); operator delete(c); } At<void*>(handle, 8) = 0; At<void*>(handle, 0xC) = 0; }
extern "C" void __fastcall HandleRelease(void* handle) { CHECK(IsHandle(handle)); LetGo(handle); Log("release"); }
static bool __fastcall TakeControl(void* game, void*, const void* thing, void* handle, long priority)
{
    CHECK(game == g_game && IsSubject(thing) && IsHandle(handle) && priority == 4); if (!At<void*>(handle, 0xC)) Hold(handle); Log("start"); return ++g_run.starts > g_startsNeeded;
}

// the same steps, told by the test
static bool Stop() { return g_model.asked++ == g_terminate; }
static void Frame() { Tick(g_model); Want("frame"); }
static bool WantControl() { Want("start"); return ++g_model.starts > g_startsNeeded; }
static bool WantStop() { if (!Stop()) return false; Want("go-on"); Want("end-movie"); return true; }          // a thread that is ending takes the pause back and ends the movie
static bool WantLine(const char* text)                                                                       // false: the thread ends during or after the line
{
    if (!(g_health > 0.0f)) return true;
    Want("speak"); Want(text); g_model.left = g_busy;
    while (g_model.left > 0) { Frame(); if (WantStop()) return false; }
    return !WantStop();
}
static int Movies() { int n = 0; for (const char* p = g_want; (p = strstr(p, "end-movie")) != 0; ++p) ++n; return n; }
static void Reset(int busy, int terminate, float health, int starts)
{
    ++g_runs; g_log[0] = g_want[0] = 0; memset(&g_run, 0, sizeof g_run); g_model = g_run; g_busy = busy; g_terminate = terminate; g_health = health; g_startsNeeded = starts;
    g_strings = g_things = g_blocks = g_bases = g_movies = g_paused = 0; g_movie = 0; memset(g_live, 0, sizeof g_live);
}
static void Compare(int blocks)
{
    if (strcmp(g_log, g_want)) { Fail(__LINE__, "other steps"); if (g_fails < 20) printf("   ran      %s\n   expected %s\n", g_log, g_want); }
    CHECK(!memcmp(&g_run, &g_model, sizeof g_run) && !g_movie && !g_paused && !g_strings && !g_things && !g_bases); CHECK(g_blocks == blocks); CHECK(g_movies == Movies());
}
static void Tables()
{
    int i; for (i = 0; i < 1024; ++i) g_table[i] = (void*)Wrong; for (i = 0; i < 79; ++i) g_things_table[i] = (void*)Wrong; for (i = 0; i < 64; ++i) g_handle_table[i] = (void*)Wrong;
    g_game[0] = g_table; g_hero[0] = g_things_table; g_handle_table[12] = (void*)ScriptThing; g_handle_table[13] = (void*)Speak; g_handle_table[26] = (void*)Performing;
    g_table[7] = (void*)NewFrame; g_table[8] = (void*)TakeControl; g_table[70] = (void*)Hero; g_table[264] = (void*)Health; g_table[370] = (void*)Start; g_table[379] = (void*)Pause;
}
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@BaseEnd@4")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@BaseNew@4")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@ClassEnd@4")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=@Performing@4")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_Unused")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_Unused")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=@Speak@32")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=@ScriptThing@12")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_Unused")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_Unused")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_Unused")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=@HandleRelease@4")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@Terminating@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextEnd@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextNew@16")
#pragma comment(linker, "/alternatename:@Function@4=?Main@CPersonalScript_AardvarkScript@NScript@@UAEXXZ")
extern "C" void __fastcall Function(void* self);
static void* g_handle; static const char* const DEMON = "DEMON";
static bool IsHandle(void* h) { if (!g_handle) g_handle = h; int live = 0; for (int i = 0; i < 4; ++i) live += g_live[i] == h; return h == g_handle && live == 1; }
static bool IsSubject(const void* t) { return IsThing(t, DEMON); }
static void Flags() { }
static void* __fastcall Named(void* game, void*, Thing* result, const Text* name) { CHECK(game == g_game && !strcmp(name->p, DEMON)); return Give(result, DEMON); }
static void __fastcall Wait(void* game, void*, float seconds) { CHECK(game == g_game && g_paused == 1); Log(seconds == 1.0f ? "wait-1" : seconds == 2.0f ? "wait-2" : "wait-wrong"); }
static void Model()
{
    while (!WantControl()) { Frame(); if (Stop()) return; }
    if (Stop()) return;
    Want("movie"); Want("pause"); Want("wait-1");
    if (!WantLine("Smack my bitch up")) return;
    Want("wait-2"); Want("go-on"); Want("end-movie"); Want("release");
}
int main()
{
    Tables(); g_table[72] = (void*)Named; g_table[376] = (void*)Wait; g_method = 0; At<void*>(g_self, 0x40) = g_game;
    static const float healths[] = { -1.0f, 0.0f, 0.5f };
    for (int health = 0; health < 3; ++health) for (int busy = 0; busy < 4; ++busy) for (int starts = 0; starts < 4; ++starts) for (int terminate = -1; terminate < 10; ++terminate) {
        Reset(busy, terminate, healths[health], starts); g_handle = 0; Model(); Function(g_self); Compare(0);
    }
    printf(g_fails ? "00efc500_TEST FAIL\n" : "00efc500_TEST PASS\n");
    return g_fails ? 1 : 0;
}
