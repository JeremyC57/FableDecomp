// Behaviour test for CM_HeroInsideHouse::Main 0x00E96660, linked with the row's object. Every call that the function makes on the game, the handle, the cast, the movie, the things and the
// script is written into a trace. Each case has the trace of the whole run; then the thread is ended at each of its checks in turn: the trace must stop there and what was made must be ended once.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct SString { const char* text; };                                                      // CCharString
struct SInfo { unsigned long count; void (__fastcall* drop)(void*); void* data; };         // CCPPointerInfo
struct SVector { float x, y, z; };                                                         // C3DVector
struct SImp { void** table; const char* name; SVector position; };                         // what a CScriptThing points at
struct SThing { const void* table; SImp* data; SInfo* info; };                             // CScriptThing, 0xc bytes
struct SHandle { const void* table; void* pointer; void* data; SInfo* info; };             // the scripted handle and the movie, 0x10 bytes
struct SGame { void** table; };
struct SScript { void* table; SGame* game; SThing me; unsigned char* parent; unsigned char* master; };   // the entity script: Game +4, Me +8, ParentClass +0x14, PMasterData +0x18

#define DISTANCE_BEFORE false
#define COUNTED_THINGS true

static char g_trace[16384]; static int g_length, g_faults, g_checks, g_stop, g_distance, g_grants, g_frames;
static int g_near, g_start, g_open, g_end; static bool g_valid, g_nowhere; static unsigned long g_count;   // what the case asks for
static const SString* g_strings[16]; static int g_live;
static void* g_slots[700]; static void* g_thingSlots[79]; static void* g_impSlots[79]; static SGame g_game = { g_slots };
static SImp g_imps[12]; static SImp g_meImp = { g_impSlots, "me" }; static SImp g_heroImp = { g_impSlots, "hero" }; static SThing g_hero = { g_thingSlots, &g_heroImp, 0 };
static struct { const void* at; char name[48]; } g_made[12]; static int g_objects;          // what is made and not ended yet
static SInfo g_infos[16]; static int g_infoState[16], g_infoCount;                          // 1 in use, 2 dropped, 3 freed
static SHandle g_entry; static void** g_cast;
static unsigned char g_parent[0x5c], g_master[0x64]; static SScript g_script;
extern "C" SVector NullPosition; SVector NullPosition;
extern "C" const int BaseTable; extern "C" const int MovieTable; extern "C" const int HandleTable;   // the class tables that the row's object writes
#pragma comment(linker, "/alternatename:_BaseTable=??_7CScriptGameResourceObjectBase@@6B@")
#pragma comment(linker, "/alternatename:_MovieTable=??_7CScriptGameResourceObjectMovieBase@@6B@")
#pragma comment(linker, "/alternatename:_HandleTable=??_7CScriptGameResourceObjectScriptedThingBase@@6B@")

static void Say(const char* what)
{
    int n = strlen(what); if (g_length + n + 2 > (int)sizeof g_trace) { ++g_faults; return; }
    memcpy(g_trace + g_length, what, n); g_trace[g_length + n] = '\n'; g_trace[g_length += n + 1] = 0;
}
static void Say(const char* what, const char* a, const char* b = 0, const char* c = 0, const char* d = 0)
{
    char line[400]; sprintf(line, "%s %s%s%s%s%s%s%s", what, a, b ? " " : "", b ? b : "", c ? " " : "", c ? c : "", d ? " " : "", d ? d : ""); Say(line);
}
static void Need(bool right) { if (!right) ++g_faults; }
extern "C" void NotReached() { printf("FAIL a function of another row is called\n"); exit(1); }

// what is made must be ended once, at the same address
static void Make(const void* at, const char* name)
{
    int i = 0; while (i < 12 && g_made[i].at) ++i; if (i == 12) { printf("FAIL too many objects\n"); exit(1); }
    g_made[i].at = at; strcpy(g_made[i].name, name); Say("made", name);
}
static const char* Name(const void* at) { for (int i = 0; i < 12; ++i) if (g_made[i].at == at) return g_made[i].name; ++g_faults; return "?"; }
static void End(const void* at) { for (int i = 0; i < 12; ++i) if (g_made[i].at == at) { Say("ended", g_made[i].name); g_made[i].at = 0; return; } ++g_faults; Say("ended ?"); }

// the counted blocks: the last reference drops the data and frees the block
static void __fastcall Drop(void* data)
{
    for (int i = 0; i < g_infoCount; ++i) if (data == &g_infoState[i]) { Need(g_infos[i].count == 0 && g_infoState[i] == 1); g_infoState[i] = 2; Say("dropped"); return; }
    ++g_faults;
}
void __cdecl operator delete(void* p)
{
    for (int i = 0; i < g_infoCount; ++i) if (p == &g_infos[i]) { Need(g_infos[i].count == 0 && g_infoState[i] == 2); g_infoState[i] = 3; Say("freed"); return; }
    ++g_faults;
}
static SInfo* NewInfo()
{
    if (g_infoCount == 16) { printf("FAIL too many blocks\n"); exit(1); }
    SInfo* info = &g_infos[g_infoCount]; info->count = g_count; info->drop = Drop; info->data = &g_infoState[g_infoCount]; g_infoState[g_infoCount++] = 1; return info;
}

// CCharString: each one is made once and ended once
static const char* Text(const SString* s) { for (int i = 0; i < 16; ++i) if (g_strings[i] == s) return s->text; ++g_faults; return "?"; }
extern "C" SString* __fastcall MakeString(SString* self, int, const char* text, long length)
{
    Need(length == -1); int i = 0; while (i < 16 && g_strings[i]) ++i;
    if (i == 16) { printf("FAIL too many strings\n"); exit(1); }
    g_strings[i] = self; self->text = text; ++g_live; return self;
}
extern "C" void __fastcall EndString(SString* self)
{
    for (int i = 0; i < 16; ++i) if (g_strings[i] == self) { g_strings[i] = 0; --g_live; self->text = 0; return; }
    ++g_faults;
}
extern "C" bool __fastcall Terminating(SScript* self) { Need(self == &g_script); Say("check"); return ++g_checks == g_stop; }

// the handles and the movie: object 1, 2, ... in the order of their making
extern "C" SHandle* __fastcall MakeBase(SHandle* self) { char n[16]; sprintf(n, "object %d", ++g_objects); self->table = &g_entry; self->pointer = 0; self->data = &g_entry; self->info = (SInfo*)&g_entry; Make(self, n); return self; }
extern "C" void __fastcall EndBase(SHandle* self) { Need(self->table == &BaseTable && !self->data && !self->info); End(self); }
static const char* Handle(const SHandle* self) { Need(self->table == &HandleTable); return Name(self); }
extern "C" bool __fastcall HandleValid(const SHandle* self) { Handle(self); Need(!self->data && !self->info); return g_valid; }
extern "C" void __fastcall ReleaseHandle(SHandle* self) { Say("release", Handle(self)); }

// the cast, map<CCharString, handle>: its constructor is in the row's object and takes the head node from malloc
extern "C" SHandle* __fastcall FindCast(void** self, int, const SString* key) { Need((!g_cast || g_cast == self) && *self); g_cast = self; Say("cast", Text(key)); return &g_entry; }
extern "C" void __fastcall EndCast(void** self) { Need(g_cast && self == g_cast); free(*self); g_cast = 0; Say("cast is over"); }
extern "C" void __fastcall Cutscene(const SString* name, void** cast, void* flags, void* strings, bool skip, bool load) { Need(g_cast && cast == g_cast && !flags && !strings && !skip && load); Say("cutscene", Text(name)); }

// things: made by the game, each with a name
static const char* Thing(const SThing* thing) { return thing == &g_hero ? "hero" : thing == &g_script.me ? "me" : Name(thing); }
static SThing* NewThing(SThing* result, const char* name, bool counted)
{
    int i = 0; while (i < 12 && g_imps[i].name) ++i; if (i == 12) { printf("FAIL too many things\n"); exit(1); }
    g_imps[i].table = g_impSlots; g_imps[i].name = name; result->table = g_thingSlots; result->data = &g_imps[i]; result->info = counted ? NewInfo() : 0; Make(result, name); return result;
}
static SVector* __fastcall ImpPosition(SImp* self) { Need(self->table == g_impSlots); return &self->position; }
static const char* Place(const SVector* position) { if (position == &NullPosition) return "nowhere"; for (int i = 0; i < 12; ++i) if (position == &g_imps[i].position) return g_imps[i].name; ++g_faults; return "?"; }
extern "C" bool __fastcall Distance(const SThing* a, const SThing* b, float distance)
{
    char n[40]; sprintf(n, "%.9g", distance); bool yes = g_distance++ < g_near ? DISTANCE_BEFORE : !DISTANCE_BEFORE; Say("distance", Thing(a), Thing(b), n, yes ? "yes" : "no"); return yes;
}

static void Frame();

// the game interface, by slot
static void __fastcall NewScriptFrame(SGame* self) { Need(self == &g_game); Say("frame"); ++g_frames; Frame(); }
static bool __fastcall StartScriptingEntity(SGame* self, int, const SThing* thing, SHandle* handle, int priority)
{
    Need(self == &g_game && priority == 4 && !handle->data && !handle->info); bool yes = g_grants++ >= g_start; Say("take", Thing(thing), Handle(handle), yes ? "yes" : "no");
    if (yes) { handle->data = &g_entry; handle->info = NewInfo(); } return yes;
}
static SThing* __fastcall GetHero(SGame* self) { Need(self == &g_game); return &g_hero; }
static void __fastcall StartMovieSequence(SGame* self, int, const SString* name, SHandle* movie)
{
    Need(self == &g_game && *Text(name) == 0 && movie->table == &MovieTable && !movie->data && !movie->info); Say("movie", Name(movie)); movie->data = &g_entry; movie->info = NewInfo();
}
static void __fastcall PauseAll(SGame* self, int, bool on) { Need(self == &g_game); Say("pause all", on ? "on" : "off"); }
static void Frame() { if (g_frames == g_open) g_parent[0x50] = 1; }
extern "C" const int ThingTable;
#pragma comment(linker, "/alternatename:_ThingTable=??_7CScriptThing@@6B@")
extern "C" void __fastcall EndClass(SThing* self) { Need(self->table == &ThingTable && !self->data && !self->info); End(self); }   // the end of ~CScriptThing, which is in the row's object
extern "C" SHandle* __fastcall AssignHandle(SHandle* self, int, const SHandle* from) { Need(self == &g_entry); Say("into the cast", Handle(from)); return self; }
extern "C" void __fastcall Bodyguards(unsigned char* self, int, SString a, SString b) { Need(self == g_parent); Say("bodyguards", Text(&a), Text(&b)); EndString(&b); EndString(&a); }
static SVector* __fastcall ThingPosition(SThing* self) { Say("position of", Thing(self)); return &self->data->position; }
static SThing* __fastcall GetThing(SGame* self, int, SThing* result, const SString* name) { Need(self == &g_game); NewThing(result, Text(name), true); if (g_nowhere && !strcmp(Text(name), "BarrierHere")) result->data = 0; return result; }
static void __fastcall OpenDoor(SGame* self, int, const SThing* door) { Need(self == &g_game); Say("open", Thing(door)); }
static void __fastcall SetDrawable(SGame* self, int, const SThing* thing, bool on) { Need(self == &g_game && !on); Say("hidden", Thing(thing)); }
static SThing* __fastcall CreateEffect(SGame* self, int, SThing* result, const SString* name, const SVector* position, const SString* bone, float angle, bool a, bool b)
{
    Need(self == &g_game && *Text(bone) == 0 && angle == 0 && !a && !b); Say("effect at", Place(position)); return NewThing(result, Text(name), true);
}
static SThing* __fastcall CreateBarrier(SGame* self, int, SThing* result, float radius, const SVector* position, const SVector* other, SString name)
{
    char n[20]; Need(self == &g_game && !other && *Text(&name) == 0); sprintf(n, "%.9g", radius); Say("barrier", n, "at", Place(position)); EndString(&name); return NewThing(result, "barrier", true);
}
static void __fastcall Teleporting(SGame* self, int, bool on) { Need(self == &g_game); Say("teleporting", on ? "on" : "off"); }
static void __fastcall RemoveThing(SGame* self, int, const SThing* thing, bool a, bool b) { Need(self == &g_game && !a && b); Say("remove", Thing(thing)); }
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_NotReached")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_NotReached")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_NotReached")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_NotReached")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_NotReached")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_NotReached")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_NotReached")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_NotReached")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_NotReached")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:??1?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE@XZ=@EndCast@4")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@EndBase@4")
#pragma comment(linker, "/alternatename:?RunCutsceneMacro@@YIXABVCCharString@@AAV?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@PAV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@3@PAV?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@3@_N4@Z=@Cutscene@24")
#pragma comment(linker, "/alternatename:??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z=@AssignHandle@12")
#pragma comment(linker, "/alternatename:??A?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEAAVCScriptGameResourceObjectScriptedThingBase@@ABVCCharString@@@Z=@FindCast@12")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=@ReleaseHandle@4")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=@HandleValid@4")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@MakeBase@4")
#pragma comment(linker, "/alternatename:?SendBodyguardsToTheRightPlace@CV_HauntedHouseScript@NScript@@QAEXVCCharString@@0@Z=@Bodyguards@16")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndClass@4")
#pragma comment(linker, "/alternatename:?NullCoord@CScriptThing@@1VC3DVector@@A=_NullPosition")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Terminating@4")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=@Distance@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")

extern "C" void __fastcall Main(SScript* self);
#pragma comment(linker, "/alternatename:@Main@4=?Main@CM_HeroInsideHouse@CV_HauntedHouseScript@NScript@@EAEXXZ")

static int Fail(const char* what, int value) { printf("FAIL %s %d\n%s", what, value, g_trace); return 1; }
static int Count(const char* text, const char* part) { int n = 0; for (const char* p = text; (p = strstr(p, part)) != 0; p += strlen(part)) ++n; return n; }
static void Run(int stop)
{
    g_length = g_faults = g_checks = g_distance = g_grants = g_frames = g_live = g_objects = g_infoCount = 0; g_trace[0] = 0; g_stop = stop; g_cast = 0;
    memset(g_strings, 0, sizeof g_strings); memset(g_made, 0, sizeof g_made); memset(g_imps, 0, sizeof g_imps); memset(g_infoState, 0, sizeof g_infoState);
    g_script.table = 0; g_script.game = &g_game; g_script.me.table = g_thingSlots; g_script.me.data = &g_meImp; g_script.me.info = 0; g_script.parent = g_parent; g_script.master = g_master;
    Main(&g_script);
}
// The trace that is wanted: the text up to check number stop (0: all of it); then what is made and not ended is ended, the last one first. An object with a counted block and one reference drops its data
// and frees the block before its own end.
static void Want(char* want, const char* whole, int stop)
{
    char names[12][48]; bool owns[12]; int n = 0, checks = 0; *want = 0; const char* p = whole; bool over = false;
    while (*p && !over)
    {
        char line[200]; int length = strchr(p, '\n') - p; memcpy(line, p, length); line[length] = 0; p += length + 1;
        if (!strncmp(line, "ended ", 6))
        {
            int i = n - 1; while (i >= 0 && strcmp(names[i], line + 6)) --i;
            if (i < 0) { printf("FAIL the test's own text: %s\n", line); exit(1); }
            if (owns[i] && g_count == 1) strcat(want, "dropped\nfreed\n");
            for (--n; i < n; ++i) { strcpy(names[i], names[i + 1]); owns[i] = owns[i + 1]; }
        }
        strcat(strcat(want, line), "\n");
        if (!strncmp(line, "made ", 5)) { strcpy(names[n], line + 5); owns[n++] = strncmp(line + 5, "object", 6) ? COUNTED_THINGS : false; }
        const char* object = strstr(line, "object ");
        if (object && (!strncmp(line, "movie ", 6) || !strncmp(line, "take ", 5) && strstr(line, " yes"))) for (int i = 0; i < n; ++i) if (!strncmp(names[i], object, 8)) owns[i] = true;
        if (!strcmp(line, "check") && ++checks == stop) over = true;
    }
    if (over) while (n--) { if (owns[n] && g_count == 1) strcat(want, "dropped\nfreed\n"); strcat(strcat(strcat(want, "ended "), names[n]), "\n"); }
    else if (n) { printf("FAIL the test's own text: %d objects stay\n", n); exit(1); }
}
static int Leftovers()
{
    if (g_faults || g_live || g_cast) return 1;
    for (int i = 0; i < 12; ++i) if (g_made[i].at) return 1;
    for (int k = 0; k < g_infoCount; ++k) if (g_count == 1 ? g_infoState[k] != 3 : g_infoState[k] != 1 || g_infos[k].count != g_count - 1) return 1;
    return 0;
}
static void Before() { if (g_open == 0) g_parent[0x50] = 1; }
static void After(unsigned char* parent, const char* want)
{
    if (g_open && Count(want, "frame\n") >= g_open) parent[0x50] = 1;
    if (strstr(want, "cast is over")) parent[0x53] = 1;
}
static int Case(const char* whole)
{
    int checks = Count(whole, "check\n"); static char want[16384];
    for (int stop = 0; stop <= checks; ++stop)                                               // 0: the thread is not ended
    {
        unsigned char parent[sizeof g_parent], master[sizeof g_master]; memset(g_parent, 0, sizeof g_parent); memset(g_master, 0, sizeof g_master); Before();
        memcpy(parent, g_parent, sizeof parent); memcpy(master, g_master, sizeof master); Run(stop); Want(want, whole, stop);
        if (strcmp(g_trace, want)) { printf("wanted\n%s\n", want); return Fail("trace, thread ended at check", stop); }
        if (Leftovers()) return Fail("a wrong argument or an object that stays", g_faults);
        After(parent, want);
        if (memcmp(parent, g_parent, sizeof parent) || memcmp(master, g_master, sizeof master)) return Fail("flags, thread ended at check", stop);
    }
    return 0;
}

#define WAIT "frame\ncheck\n"
#define BEGIN "made DoorToLock\nopen DoorToLock\nhidden DoorToLock\n"
#define FAR_AWAY "distance me hero 1 no\n" WAIT
#define HERE(place) "distance me hero 1 yes\ncheck\nmade BarrierHere\neffect at " place "\nmade NEW_RED_FORCEFIELD_IDLE_SMALL_01\neffect at " place "\nmade NEW_RED_FORCEFIELD_IDLE_SMALL_02\n" \
    "teleporting off\nbodyguards HH_BGuard1 HH_BGuard2\nmade M_ThePhysBarrier\nposition of M_ThePhysBarrier\nbarrier 8 at M_ThePhysBarrier\nmade barrier\nended M_ThePhysBarrier\nmade object 1\n"
#define BUSY "take hero object 1 no\n" WAIT
#define SCENE "take hero object 1 yes\ncheck\ncast HERO\ninto the cast object 1\nmade object 2\nmovie object 2\npause all on\ncutscene CS_HAUNTED_DOORCLOSES\npause all off\nended object 2\ncast is over\nended object 1\n"
#define END(place) "check\nteleporting on\nremove barrier\nremove DoorToLock\nremove NEW_RED_FORCEFIELD_IDLE_SMALL_01\nremove NEW_RED_FORCEFIELD_IDLE_SMALL_02\n" \
    "effect at " place "\nmade NEW_RED_FORCEFIELD_IDLE_SMALL_01_OFF\nended NEW_RED_FORCEFIELD_IDLE_SMALL_01_OFF\neffect at " place "\nmade NEW_RED_FORCEFIELD_IDLE_SMALL_02_OFF\nended NEW_RED_FORCEFIELD_IDLE_SMALL_02_OFF\n" \
    "ended barrier\nended NEW_RED_FORCEFIELD_IDLE_SMALL_02\nended NEW_RED_FORCEFIELD_IDLE_SMALL_01\nended BarrierHere\nended DoorToLock\n"

static void Set(int near_, int start, int open, bool valid, unsigned long count, bool nowhere) { g_near = near_; g_start = start; g_open = open; g_valid = valid; g_count = count; g_nowhere = nowhere; }
int main()
{
    for (int i = 0; i < 700; ++i) g_slots[i] = (void*)NotReached;
    for (int k = 0; k < 79; ++k) g_thingSlots[k] = g_impSlots[k] = (void*)NotReached;
    g_slots[7] = (void*)NewScriptFrame; g_slots[8] = (void*)StartScriptingEntity; g_slots[70] = (void*)GetHero; g_slots[72] = (void*)GetThing; g_slots[100] = (void*)CreateEffect; g_slots[105] = (void*)CreateBarrier;
    g_slots[108] = (void*)RemoveThing; g_slots[370] = (void*)StartMovieSequence; g_slots[379] = (void*)PauseAll; g_slots[425] = (void*)OpenDoor; g_slots[511] = (void*)SetDrawable; g_slots[565] = (void*)Teleporting;
    g_thingSlots[6] = (void*)ThingPosition; g_impSlots[6] = (void*)ImpPosition;
    Set(2, 1, 5, false, 1, false); if (Case(BEGIN FAR_AWAY FAR_AWAY HERE("BarrierHere") BUSY SCENE WAIT WAIT END("BarrierHere"))) return 1;
    Set(0, 0, 0, true, 2, true); if (Case(BEGIN HERE("nowhere") "release object 1\n" SCENE END("nowhere"))) return 1;
    Set(1, 3, 5, false, 1, true); if (Case(BEGIN FAR_AWAY HERE("nowhere") BUSY BUSY BUSY SCENE WAIT END("nowhere"))) return 1;
    printf("00e96660_TEST PASS\n");
    return 0;
}
