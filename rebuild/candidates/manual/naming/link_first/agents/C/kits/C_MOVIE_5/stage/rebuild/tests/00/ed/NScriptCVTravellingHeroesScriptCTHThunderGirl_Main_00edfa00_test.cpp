// Behaviour test for 0x00EDFA00: CTH_ThunderGirl::Main() -- waits under control for the scene with Thunder, answers the hero, then walks off and is removed out of sight
// Runs the function from the row's object, with the thread ending at each point where it asks: the wait for control, the talk (alive or not, a line of 0 to 2 frames),
// the two waits for the scene, and the way out. Every movie object is constructed and ended once, the pause is taken back before it, and every text, thing and counted block is given back.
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
#pragma comment(linker, "/alternatename:??_GCBaseClass@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@ClassEnd@4")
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
#pragma comment(linker, "/alternatename:??_GCIsThingAlive@NScript@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ=_Unused")
#pragma comment(linker, "/alternatename:??RCIsThingAlive@NScript@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:??1CIsThingAlive@NScript@@UAE@XZ=@PredicateEnd@4")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsOver@@YI_NABVCScriptThing@@0M@Z=@Over@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextEnd@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextNew@16")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=@HandleRelease@4")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=@HandleValid@4")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Terminating@4")
#pragma comment(linker, "/alternatename:?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=@SetPredicate@12")
#pragma comment(linker, "/alternatename:@Function@4=?Main@CTH_ThunderGirl@CV_TravellingHeroesScript@NScript@@EAEXXZ")
extern "C" void __fastcall Function(void* self);
static bool g_valid, g_onScreen, g_late; static int g_startAt, g_doneAt, g_goneAt; static Count* g_mine; static const char g_position[4] = "";
static bool IsHandle(void* h) { return h == g_parent + 0x58; }
static bool IsMe(const void* t) { return t == g_self + 8; }
static bool IsSubject(const void* t) { return IsMe(t); }
static void Flags() { At<bool>(g_parent, 0x79) = g_run.frames >= g_startAt; At<bool>(g_parent, 0x7A) = g_run.frames >= g_doneAt; }
extern "C" void __fastcall SetPredicate(void* self, void*, void* predicate) { CHECK(self == g_self && At<Count*>(predicate, 0xC) == g_mine && g_mine->Refs == 2); Log("predicate"); }
extern "C" void __fastcall PredicateEnd(void* predicate) { CHECK(At<Count*>(predicate, 0xC) == g_mine); --g_mine->Refs; Log("predicate-end"); }
extern "C" bool __fastcall HandleValid(const void* handle) { CHECK(IsHandle((void*)handle)); return g_valid; }
extern "C" bool __fastcall Over(const void* a, const void* b, float distance) { CHECK(IsMe(a) && IsHero(b) && distance == 10.0f); Log("distance"); return g_run.frames >= g_goneAt; }
static bool __fastcall Talked(void* me, void*, const Text* by) { CHECK(IsMe(me) && !strcmp(by->p, "SCRIPT_NAME_HERO")); return g_talked && g_run.frames == 2; }
static const void* __fastcall Position(void* me) { CHECK(IsMe(me)); return g_position; }
static bool __fastcall OnScreen(void* game, void*, const void* position) { CHECK(game == g_game && position == g_position); Log("camera"); return g_onScreen && g_run.frames == g_goneAt; }
static void __fastcall Persistent(void* game, void*, const void* t, bool on) { CHECK(game == g_game && IsMe(t) && on); Log("persistent"); }
static void __fastcall Remove(void* game, void*, const void* t, bool a, bool b) { CHECK(game == g_game && IsMe(t) && !a && b); Log("remove"); }
static void __fastcall Movement(void* game, void*, const void* t, bool on) { CHECK(game == g_game && IsMe(t) && !on); Log("movement"); }
static void ByValue(const Thing& t, const char* what) { CHECK(t.data == (void*)g_parent && t.info == g_mine && g_mine->Refs == 2); --g_mine->Refs; Log(what); }     // the callee ends the copy it was given
static void __fastcall Pushable(void* game, void*, Thing t, bool on) { CHECK(game == g_game && !on); ByValue(t, "pushable"); }
static void __fastcall FiniteTime(void* game, void*, Thing t, bool on) { CHECK(game == g_game && !on); ByValue(t, "finite-time"); }
static const char* const THUNDER = "TH_Thunder"; static const char* const MARKER = "TH_ThunderGirlMarker2"; static const char* const EXIT = "MK_TH_EXIT";
static void* __fastcall Named(void* game, void*, Thing* result, const Text* name)
{
    const char* n = !strcmp(name->p, THUNDER) ? THUNDER : !strcmp(name->p, MARKER) ? MARKER : !strcmp(name->p, EXIT) ? EXIT : 0; CHECK(game == g_game && n); return Give(result, n);
}
static void __fastcall Teleport(void* game, void*, const void* t, const void* to, bool a) { CHECK(game == g_game && IsMe(t) && IsThing(to, MARKER) && !a); Log("teleport"); }
static void __fastcall LookAt(void* game, void*, const void* t, const void* at) { CHECK(game == g_game && IsMe(t) && IsThing(at, THUNDER)); Log("look"); }
static void __fastcall Facing(void* game, void*, const void* t, const void* at, bool a) { CHECK(game == g_game && IsMe(t) && IsThing(at, THUNDER) && !a && g_paused == 1 && At<char>(g_parent, 0x78) == 1); Log("face"); }
static void __fastcall MoveTo(void* handle, void*, const void* to, float speed, long type, bool a, bool b, bool c, bool d) { CHECK(IsHandle(handle) && IsThing(to, EXIT) && speed == 1.0f && type == 1 && !a && b && !c && d); Log("walk"); }
static int g_talking;                                                                                        // ThunderKidsTalking at the end
static void Model()
{
    Want("predicate"); Want("predicate-end"); Frame(); if (Stop()) return;
    Want("persistent"); if (g_late) { if (Stop()) return; Want("remove"); }
    Want("movement"); Want("pushable"); if (g_valid) Want("release");
    while (!WantControl()) { Frame(); if (Stop()) return; }
    if (Stop()) return;
    Want("teleport"); Want("look"); Want("finite-time");
    while (g_model.frames < g_startAt) {
        Frame(); if (Stop()) return;
        if (g_talked && g_model.frames == 2) {
            if (Stop()) return;
            g_talking = 1; Want("movie"); Want("pause"); if (!WantLine("TEXT_QST_B14_THUNDER_GIRLCHAT")) return;
            Want("face"); g_talking = 0; Want("go-on"); Want("end-movie");
        }
    }
    if (Stop()) return;
    while (g_model.frames < g_doneAt) { Frame(); if (Stop()) return; }
    if (Stop()) return;
    Want("walk");
    for (;;) {
        Want("distance");
        if (g_model.frames >= g_goneAt) { Want("camera"); if (!(g_onScreen && g_model.frames == g_goneAt)) { if (Stop()) return; Want("remove"); return; } }
        Frame(); if (Stop()) return;
    }
}
int main()
{
    Tables(); g_things_table[6] = (void*)Position; g_things_table[27] = (void*)Talked; g_handle_table[5] = (void*)MoveTo; g_table[72] = (void*)Named; g_table[108] = (void*)Remove;
    g_table[421] = (void*)OnScreen; g_table[472] = (void*)Teleport; g_table[475] = (void*)Facing; g_table[477] = (void*)Persistent; g_table[498] = (void*)LookAt;
    g_table[529] = (void*)Movement; g_table[844] = (void*)Pushable; g_table[847] = (void*)FiniteTime; g_method = 2;
    static const float healths[] = { -1.0f, 0.0f, 0.5f }; static char master[0x10]; At<void*>(g_self, 4) = g_game; At<void*>(g_self, 0x14) = g_parent; At<void*>(g_self, 0x18) = master;
    for (int kind = 0; kind < 16; ++kind) for (int health = 0; health < 3; ++health) for (int busy = 0; busy < 3; ++busy) for (int phase = 0; phase < 24; ++phase) for (int terminate = -1; terminate < 14; ++terminate) {
        g_valid = kind & 1; g_talked = (kind & 2) != 0; g_onScreen = (kind & 4) != 0; g_late = (kind & 8) != 0; if (!g_talked && (health || busy)) continue;
        Reset(busy, terminate, healths[health], phase & 1); g_startAt = 1 + phase / 2 % 3; g_doneAt = g_startAt + phase / 6 % 2; g_goneAt = g_doneAt + phase / 12 + (phase & 1);
        memset(g_parent, 0x5A, sizeof g_parent); memset(master, 0x5A, sizeof master); At<long>(master, 4) = g_late ? 901 : 900; g_talking = 0x5A;
        void* handle = g_parent + 0x58; At<void*>(handle, 0) = g_handle_table; At<void*>(handle, 8) = 0; At<void*>(handle, 0xC) = 0; if (g_valid) Hold(handle);
        g_mine = NewCount(); At<void*>(g_self, 8) = g_things_table; At<void*>(g_self, 0xC) = g_parent; At<Count*>(g_self, 0x10) = g_mine; Flags();
        Model(); Function(g_self); Compare(At<void*>(handle, 0xC) ? 2 : 1);                                    // left: the count of the thing itself, and the handle that the quest holds
        CHECK(g_mine->Refs == 1 && At<char>(g_parent, 0x78) == (char)g_talking); operator delete(g_mine); LetGo(handle);
    }
    printf(g_fails ? "00edfa00_TEST FAIL\n" : "00edfa00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
